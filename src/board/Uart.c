#include "Uart.h"
#include "Lpuart_Uart_Ip.h"
#include "Lpuart_Uart_Ip_Irq.h"

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
//############################################## PC 시리얼
static uint8     g_bufferPC[UART_SIZE_PC];
static RING_BUFFER g_ringPC;
RING_BUFFER*       gp_ringPC;
static uint8     g_instPC;
static uint8     g_rxPC;

//############################################## EIS 시리얼
static uint8_t     g_bufferEIS[UART_SIZE_EIS];
static RING_BUFFER g_ringEIS;
RING_BUFFER*       gp_ringEIS;
static uint8_t     g_instEIS;
static uint8_t     g_rxEIS;
static bool        g_isErrorEIS;

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
void Uart_Callback(const uint8 _inst, const Lpuart_Uart_Ip_EventType _event, void* _p_user_data)
{
	(void)_p_user_data;

	if (_inst == g_instPC) {
		if (_event == LPUART_UART_IP_EVENT_RX_FULL) {
			if( g_ringPC.length >= UART_SIZE_PC )
			{
				g_ringPC.read_idx =  (g_ringPC.read_idx + 1) % UART_SIZE_PC;
				g_ringPC.length   -= 1;
			}
			g_ringPC.buffer[(g_ringPC.read_idx + g_ringPC.length) % UART_SIZE_PC] = g_rxPC;
			g_ringPC.length++;

			Lpuart_Uart_Ip_SetRxBuffer(g_instPC, &g_rxPC, 1);
			Lpuart_Uart_Ip_AsyncReceive(g_instPC, &g_rxPC, 1);
		}
	}
	else if (_inst == g_instEIS) {
		if (_event == LPUART_UART_IP_EVENT_RX_FULL) {
			if( g_ringEIS.length >= UART_SIZE_EIS )
			{
				g_ringEIS.read_idx =  (g_ringEIS.read_idx + 1) % UART_SIZE_EIS;
				g_ringEIS.length   -= 1;
			}
			g_ringEIS.buffer[(g_ringEIS.read_idx + g_ringEIS.length) % UART_SIZE_EIS] = g_rxEIS;
			g_ringEIS.length++;

			Lpuart_Uart_Ip_SetRxBuffer(g_instEIS, &g_rxEIS, 1);
			Lpuart_Uart_Ip_AsyncReceive(g_instEIS, &g_rxEIS, 1);
		}
		else
		{
			g_isErrorEIS = true;
		}
	}
}

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
//############################################## PC 시리얼
extern bool UartPC_Init(uint8 _inst)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		singletone = true;
		g_instPC   = _inst;

		RingBuffer_Init(&g_ringPC, g_bufferPC, sizeof(g_bufferPC));
		gp_ringPC = &g_ringPC;
	}

	Lpuart_Uart_Ip_SetRxBuffer(g_instPC, &g_rxPC, 1);
	Lpuart_Uart_Ip_AsyncReceive(g_instPC, &g_rxPC, 1);
	return true;
}
extern uint16 UartPC_SendBuffer(uint8* _buffer, uint16 _length)
{
	volatile Lpuart_Uart_Ip_StatusType status;
	//UartPC_DisableInterrupt();
	status = Lpuart_Uart_Ip_SyncSend(g_instPC, _buffer, _length, UART_SEND_TIMEOUT);
	//UartPC_EnableInterrupt();

	return status != LPUART_UART_IP_STATUS_SUCCESS ? 0 : _length;
}
extern uint16 UartPC_SendString(char* _buffer)
{
	volatile Lpuart_Uart_Ip_StatusType status;
	uint16 len = strlen(_buffer);
	status = Lpuart_Uart_Ip_SyncSend(g_instPC, (uint8*)_buffer, len, UART_SEND_TIMEOUT);

	return status != LPUART_UART_IP_STATUS_SUCCESS ? 0 : len;
}


//############################################## EIS 시리얼
extern bool UartEIS_Init(uint8_t _inst)
{
	static uint8_t singletone = false;
	if( !singletone )
	{
		singletone = true;
		g_instEIS   = _inst;

		RingBuffer_Init(&g_ringEIS, g_bufferEIS, sizeof(g_bufferEIS));
		gp_ringEIS = &g_ringEIS;
	}

	Lpuart_Uart_Ip_SetRxBuffer(g_instEIS, &g_rxEIS, 1);
	Lpuart_Uart_Ip_AsyncReceive(g_instEIS, &g_rxEIS, 1);
	return true;
}
extern uint16_t UartEIS_SendBuffer(uint8_t* _buffer, uint16_t _length)
{
	volatile Lpuart_Uart_Ip_StatusType status;
	if(g_isErrorEIS) {
		UartEIS_Init(g_instEIS);
		g_isErrorEIS = false;
	}

	//UartEIS_DisableInterrupt();
	status = Lpuart_Uart_Ip_SyncSend(g_instEIS, _buffer, _length, UART_SEND_TIMEOUT);
	//UartEIS_EnableInterrupt();

	return status != LPUART_UART_IP_STATUS_SUCCESS ? 0 : _length;
}
extern uint16_t UartEIS_SendString(char* _buffer)
{
	volatile Lpuart_Uart_Ip_StatusType status;
	if(g_isErrorEIS) {
		UartEIS_Init(g_instEIS);
		g_isErrorEIS = false;
	}

	uint16_t len = strlen(_buffer);
	status = Lpuart_Uart_Ip_SyncSend(g_instEIS, (uint8_t*)_buffer, len, UART_SEND_TIMEOUT);

	return status != LPUART_UART_IP_STATUS_SUCCESS ? 0 : len;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Uart(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
			case 'M':
			case ' ': {
				mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
				mprint("%s", "# TX(name)  > 1:EIS(Uart6)    2: PC(Uart4)      3:          \r\n");
				mprint("%s", "# \r\n");
				mprint("%s", "# intrrupt  > Q:Disable EIS   W:Disable PC      E:     R:    T:   \r\n");
				mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
			} break;

            //#####
			case '1': UartEIS_SendBuffer((uint8_t*)"\tSEND EIS\r\n", strlen("\tSEND EIS\r\n")); break;
			case '2': UartPC_SendBuffer( (uint8_t*)"\tSEND PC\r\n",  strlen("\tSEND PC\r\n"));  break;

            //#####
            case 'Q':
            	{
            		mprint("%s", "\t EIS RX interrupt disable ... reboot \r\n");
            		UartEIS_DisableInterrupt();
            	}
            	break;
            case 'W':
            	{
            		mprint("%s", "\t PC RX interrupt disable ... reboot \r\n");
            		UartPC_DisableInterrupt();
            	}
            	break;

			//###########################
			case 'X': return 'M';  //Exit
		} // switch(toupper(key))
        mprint("%s", "Select> ");
		key = DUart_WaitCharBlocking();
		mprint("%c \r\n", key);
	} // while( true )
}
//############################################################# end Manage
#endif
