#include "Can.h"
#include "FlexCAN_Ip.h"

//cf> 아래 아이디 내용은 테스트시에 사용 되는 ID 임
#define CAN_ENABLE_32BIT_ID   //활성화시 32Bit 아이디 사용
#ifdef CAN_ENABLE_32BIT_ID
	// ExtId> 0 ~ 0x1FFFFFFF
	#define CAN_ID            0x17010000
#else
	// StdId> 0 ~ 0x7FF
	#define CAN_ID            0x100         //받는거 0x100, 보내는거 0x100 으로 되어 처리된다.
#endif

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
//############################################## PC CAN
//#define MSG_ID      20u
#define RX_MB_IDX   11U
#define TX_MB_IDX   10U

static uint8   g_instPC;
static Flexcan_Ip_MsgBuffType g_rxMsg;

static int16_t  g_can0idxLen   = -1;
static int16_t  g_can0idxLenRx;
static uint8    g_can0idxBuffer[CAN_PC_SIZE];
static uint32   g_can0idxTickStart;

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */

void FlexCan_Callback(uint8 _inst, Flexcan_Ip_EventType _event, uint32 _idxBuffer, const Flexcan_Ip_StateType* _state) {
	(void) _inst;
	(void) _state;

	switch (_event) {
	case FLEXCAN_EVENT_TX_COMPLETE: return;
	case FLEXCAN_EVENT_RX_COMPLETE:
		if (_idxBuffer == RX_MB_IDX) // MB1 received
		{
#if 0  //cf> 테스트 전용 - 필터등 테스트 시만 활성
			mprint("\t RX> ID: 0x%lX, (LEN, CS, TIME, INDEX) [%u, %lu, %lu, %u]" , g_rxMsg.msgId
																				 , g_rxMsg.dataLen
																				 , g_rxMsg.cs
																				 , g_rxMsg.time_stamp
																				 , g_rxMsg.id_hit
																		         );
			Print_StringHex(g_rxMsg.data, (int)g_rxMsg.dataLen, "HEX");
#endif
			if( FlexCAN_Ip_Receive(g_instPC, RX_MB_IDX, &g_rxMsg, false) == FLEXCAN_STATUS_SUCCESS )
			{
				//# 수신 공통 메세지 처리
				if(g_rxMsg.msgId & 0x00008000)  //조합 패킷이란 의미
				{
					uint16_t idx_can = g_rxMsg.msgId & 0x00007FFF;
					if( idx_can == 0 )
					{
						g_can0idxLen = (g_rxMsg.data[1] | (g_rxMsg.data[2] << 8)) + 1;  //+1은 STX
						g_can0idxLenRx = 0;

						g_can0idxTickStart = Systick_Get();
					}

					if( g_can0idxLen > 0)
					{
						memcpy(g_can0idxBuffer + (idx_can * 8), g_rxMsg.data, g_rxMsg.dataLen);
						g_can0idxLenRx += g_rxMsg.dataLen;
					}
				}

				//++++ 업데이트 패킷 따로 처리
			}
		}
		break;
	case FLEXCAN_EVENT_RXFIFO_COMPLETE:
		break;

	default:
		break;
	}
}
void FlexCan_CallbackError(uint8 _inst, Flexcan_Ip_EventType _event, Flexcan_Ip_StateType* _state) {
	volatile uint32 error;

	(void) _inst;
	(void) _state;

	switch (_event) {
		case FLEXCAN_EVENT_ERROR:
			error = FlexCAN_Ip_GetErrorStatus(g_instPC);
			if (error & 0x4) // if BOFFINT was set
			{
				// abort TX MB, after bus off recovery message is not send
				//xxxx FlexCAN_AbortRxTransfer(g_instPC, TX_MAILBOX);
			}
			break;

		default:
			break;
	}
}


/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
//############################################## CAN
extern bool CanPC_Init(uint8 _inst)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		singletone = true;
		g_instPC   = _inst;

		FlexCAN_Ip_Receive(g_instPC, RX_MB_IDX, &g_rxMsg, FALSE);
		CanPC_SetFilter(RX_MB_IDX, CAN_ID, 0x1FFF0000);
		CanPC_Start();
	}

	return true;
}
static bool CanPC_IsStart(void)
{
	if( FlexCAN_Ip_GetStartMode_Privileged(g_instPC) )
		return true;
	return false;
}
extern int CanPC_SetFilter(uint8 _idx, uint32 _id, uint32 _mask)
{
	Flexcan_Ip_StatusType status;
	Flexcan_Ip_DataInfoType rx_info = {
					.msg_id_type = FLEXCAN_MSG_ID_EXT,
					.data_length = 8u,
					.is_polling = false,
					.is_remote = false
			};

	if( CanPC_IsStart() )
	{
		TRACEerr("%s", "[Start] is started");
		return -1;
	}

	status = FlexCAN_Ip_SetRxMbGlobalMask_Privileged(g_instPC, _mask);
	status = FlexCAN_Ip_ConfigRxMb(g_instPC, _idx, &rx_info, _id);

	if (status != FLEXCAN_STATUS_SUCCESS)
	{
		TRACEerr("[Start] status: %d", status);
		return -1;
	}
	return 0;
}

extern int CanPC_Start(void)
{
	Flexcan_Ip_StatusType status;

	status = FlexCAN_Ip_SetStartMode(g_instPC);
	if (status != FLEXCAN_STATUS_SUCCESS)
	{
		TRACEerr("[Start] status: %d", status);
		return -1;
	}
	return 0;
}

extern int CanPC_Stop(void)
{
	Flexcan_Ip_StatusType status;

	status = FlexCAN_Ip_SetStopMode(g_instPC);
	if (status != FLEXCAN_STATUS_SUCCESS)
	{
		TRACEerr("[Stop] status: %d", status);
		return -1;
	}
	return 0;
}


//################################## CAN 전송 관련 처리
extern int CanPC_SendBuffer(uint32 _can_id, uint8* _data, uint32 _len)
{
	uint8                   mailbox  = TX_MB_IDX;
	Flexcan_Ip_StatusType   status;
	Flexcan_Ip_DataInfoType tx_info;

#ifdef CAN_ENABLE_32BIT_ID
	tx_info.is_remote		= false;	// 전송하는 메세지의 프레임 타입, DATA or REMOTE
	tx_info.msg_id_type     = FLEXCAN_MSG_ID_EXT;
	tx_info.data_length		= _len;
#else
	tx_info.is_remote		= false;	// 전송하는 메세지의 프레임 타입, DATA or REMOTE
	tx_info.msg_id_type     = FLEXCAN_MSG_ID_STD;
	tx_info.data_length		= _len;
#endif

	//status = FlexCAN_Ip_Send(g_instPC, mailbox, &tx_info, _can_id, _data);
	status = FlexCAN_Ip_SendBlocking(g_instPC, mailbox, &tx_info, _can_id, _data, 500);
	if ( status != FLEXCAN_STATUS_SUCCESS)
	{
		TRACEerr("[AddTxMessage] status: %d", status);
		return -1;
	}
	return 0;
}

//############################################## PC 처리
extern int16_t CanPC_DataIsRx(uint8_t* _rxbuffer)
{
	int16_t len = -1;

	if (g_can0idxLen > 0)
	{
		if( TICK_COMPARE( Systick_Get(), g_can0idxTickStart, 3 * 1000 ) )
		{
			//타임아웃 처리
			TRACEerr("timeout len> %d, curr> %d", g_can0idxLen, g_can0idxLenRx);
			g_can0idxLen = -1;
		}
		else
		{
			if( g_can0idxLenRx >= g_can0idxLen)
			{
				len = g_can0idxLen;
				memcpy(_rxbuffer, g_can0idxBuffer, len);
				g_can0idxLen = -1;

				return len;
			}
		}
	}
	return -1;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_CAN(void) {
    char key = 'M';
    int res;

    while (true) {
        switch (toupper(key)) {
		case 'M':
		case ' ': {
			mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
			mprint("%s", "# 2: CanPC_Start()                                          \r\n");
			mprint("%s", "# 3: CanPC_Stop()                                           \r\n");
			mprint("%s", "# 4: CanPC_SendBuffer()                                     \r\n");
			mprint("%s", "# \r\n");
			mprint("%s", "# Q: CanPC_SetFilter(0, 0x17FFFFFF, 0x1F000000)             \r\n");
			mprint("%s", "# W: CanPC_SetFilter(0, 0x1701FFFF, 0x1FFF0000)             \r\n");
			mprint("%s", "# \r\n");
			mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
		} break;

		//#####
		case 'Q':
			{
				//해당 이하 전부 - 0x17xxxxxx
				res = CanPC_SetFilter(RX_MB_IDX, 0x17FFFFFF, 0x1F000000);
				mprint("\t CanPC_SetFilter idx : %s \r\n", res < 0 ? "FAIL" : "OK");
			}
			break;
		case 'W':
			{
				//해당 이하 전부 - 0x1701xxxx 상단 메시지
				res = CanPC_SetFilter(RX_MB_IDX, 0x1701FFFF, 0x1FFF0000);
				mprint("\t CanPC_SetFilter idx : %s \r\n", res < 0 ? "FAIL" : "OK");
			}
			break;

		//#####
		case '2':
			{
				res = CanPC_Start();
				mprint("\t CanPC_Start : %s \r\n", res < 0 ? "FAIL" : "OK");
			}
			break;
		case '3':
			{
				res = CanPC_Stop();
				mprint("\t CanPC_Stop : %s \r\n", res < 0 ? "FAIL" : "OK");
			}
			break;
		case '4':
			{
				static uint16 count = 0;

				if( !CanPC_IsStart() )
				{
					mprint("%s", "\t [ERROR] not connected \r\n");
					break;
				}

				sprintf(ga_Buffer, ">>%05u ", count++);
				res = CanPC_SendBuffer(CAN_ID, (uint8*)ga_Buffer, 8);
				mprint("\t CAN_Send : %s  (%s) \r\n", res < 0 ? "FAIL" : "OK", ga_Buffer);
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
