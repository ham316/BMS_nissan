#include "App_EisCom.h"
#include "App_Can.h"
#include "../Protocol.h"
#include "../board/Gpio.h"
#include "../board/Uart.h"

/*
 * In
 *
 * 				Ready	Busy	Success
 *	Boot Comple		H		L		L
 *	Meas Start		H		H		L
 *	Meas Comple		H		H		H
 *					H		L		H(Short time)
 */

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
//## Uart 테스트 위해 바꿀수 있게 해둠.
#define MAX_PK_SIZE                      UART_SIZE_EIS
#define gp_ringTarget                    gp_ringEIS
#define UartTarget_DisableInterrupt()    UartEIS_DisableInterrupt()
#define UartTarget_EnableInterrupt()     UartEIS_EnableInterrupt()
#define UartTarget_SendBuffer            UartEIS_SendBuffer

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
static int16_t Packet_Validation(uint8* _buffer);
static void Packet_Parser(uint8* _buffer, uint16 _length);

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern void EisCom_Init(void) {

}
extern void EisCom_RunProcess(void) {
    uint8 rx_packet[MAX_PK_SIZE];
    int16_t len;

    //while (true) {
        if (gp_ringTarget->length > 0) {
        	Wait_ms(100);  //++++
            len = Packet_Validation(rx_packet);
            if (len < 0) {
                if (len != E_PK_ERR_REMAIN) {
                    TRACEerr("code: %d", len);
                }
            }
            if (len > 0) {
                Packet_Parser(rx_packet, len);
            }
        }
    //    Wait_ms(1);
    //}
}

static int16_t Packet_Validation(uint8* _buffer) {
    uint16 ii, len, total;
    uint16 rx_crc, crc;
    bool is_stx     = false;
    uint16 time_out = 3;  // 3 * 5 = 15ms >> 115200 에서 200 받을수 있는시간 대기 (1000ms / (115200/8/200)) = 대략 14 ms

    //## 패킷 1차 검사
    len = gp_ringTarget->length;
    for (ii = 0; ii < len; ++ii) {
        if (RingBuffer_PopAt(gp_ringTarget, ii) == E_PK_STX) {
            // 1. STX 위치가 처음이(0) 아니면 STX 이전은 삭제 해줌
            if (ii > 0) {
            	UartTarget_DisableInterrupt();
                RingBuffer_Remove(gp_ringTarget, ii);
                UartTarget_EnableInterrupt();
            }
            is_stx = true;
            break;
        }
    }

    //## STX 없으면 검사한거 지워버리고 리턴
    if (!is_stx) {
        if (len > 0) {
        	UartTarget_DisableInterrupt();
            RingBuffer_Remove(gp_ringTarget, len);
            UartTarget_EnableInterrupt();
        }
        return E_PK_ERR_REMAIN;
    }

    Wait_ms(1);
    //## STX가 들어 왔으면 최대 time_out 안에 들어와야 한다. 현재 200개 기준
    while (time_out--) {
        len = gp_ringTarget->length;

        // 2. 최소 사이즈 체크
        if (len >= sizeof(PK_HEADERt)) {
            // 3. 전체 길이 체크
            total = (uint16)(RingBuffer_PopAt(gp_ringTarget, 2) << 8 | RingBuffer_PopAt(gp_ringTarget, 1));
            total += 1;  //+1 > STX(1)
            // if (total > MAX_PK_SIZE) { }  //cf> 패킷 사이즈 에러는 타임아웃 으로 처리

            // 4. 패킷 완성 및 체크
            if (len >= total) {
                RingBuffer_PopAtBuffer(gp_ringTarget, _buffer, total);
                UartTarget_DisableInterrupt();
                RingBuffer_Remove(gp_ringTarget, total);  // cf> 확인한 패킷은 전체 삭제 해버린다.(순차검사 배제)
                UartTarget_EnableInterrupt();

                rx_crc = _buffer[total - 1] << 8 | _buffer[total - 2];
                crc    = CRC16_modbus(_buffer, 1, total - 3);  // 1 = STX(1), -3 = STX(1), CRC(2) 위치
                if (crc != rx_crc) {
                    TRACEerr("crc fail [rx:%04X, make:%04X]", rx_crc, crc);
                    return E_PK_ERR_CHECKSUM;
                }
                return total;
            }
        }
        Wait_ms(5);
    }  // while( time_out-- )

    // 5. 타임아웃 처리 - 에러는 DATALENGTH로 던진다.
    len = gp_ringTarget->length;
    if (len > 0) {
    	UartTarget_DisableInterrupt();
        RingBuffer_Clear(gp_ringTarget);
        UartTarget_EnableInterrupt();
        TRACEerr("timeout - clear(%u)", len);
    }
    return E_PK_ERR_DATALENGTH;
}

static void Packet_Parser(uint8* _buffer, uint16 _length) {
	(void)_length;
    PK_HEADERt* p_header = (PK_HEADERt*)_buffer;
    uint8*      p_data   = _buffer + sizeof(PK_HEADERt);

    // printflog("len: %d \r\n", p_header->length);
    // printlog("T>OP> [0x%02X] %s\r\n", p_header->opcode, E_PKars[p_header->opcode]);
    switch (p_header->opcode) {
        case E_PK_OP_NONE:
            break;

		//##### 데이터 측정 관련
		case E_PK_OP_EIS_CANCEL:
			{
				(void)p_data;;
			}
			break;
		case E_PK_OP_EIS_MEASURE:
			{
				PK_EIS_MEASURE_RESt* res = (PK_EIS_MEASURE_RESt *)p_data;
				(void)res;
			}
			break;
		case E_PK_OP_EIS_SENDDATA:
			{
				PK_EIS_SEND_DATAt* res = (PK_EIS_SEND_DATAt *)p_data;
				AppCan_Send(E_CAN_ID_EIS_MEASURE_RES1, (uint8*)&(res->freq),    8);
				AppCan_Send(E_CAN_ID_EIS_MEASURE_RES2, (uint8*)&(res->z_real),  8);
				AppCan_Send(E_CAN_ID_EIS_MEASURE_RES3, (uint8*)&(res->z_image), 8);
				AppCan_Send(E_CAN_ID_EIS_MEASURE_RES4, (uint8*)&(res->z_mag),   8);
				AppCan_Send(E_CAN_ID_EIS_MEASURE_RES5, (uint8*)&(res->z_phase), 8);
			}
			break;

		case E_PK_OP_EIS_RSRCT:
			{
				PK_EIS_RSRCTt* res = (PK_EIS_RSRCTt *)p_data;
				AppCan_Send(E_CAN_ID_EIS_RESULT_RES1, (uint8*)&(res->rs),     8);
				AppCan_Send(E_CAN_ID_EIS_RESULT_RES2, (uint8*)&(res->rct),    8);
				AppCan_Send(E_CAN_ID_EIS_RESULT_RES3, (uint8*)&(res->cdl),    8);
				AppCan_Send(E_CAN_ID_EIS_RESULT_RES4, (uint8*)&(res->soh),    8);
			}
			break;

        //##### [수정불가] 기본 프로토콜
        case E_PK_OP_PING:
			{
				PK_PINGt* ping_res = (PK_PINGt *)p_data;
				(void)ping_res;
			}
			break;
        default:
            TRACEerr("BMS  not define opcode: %02X", p_header->opcode);
            break;
    }
}


//############################################################# 전송 관련
static bool EisCom_Send(uint8_t* _buffer, uint16_t _length) {
    return UartTarget_SendBuffer(_buffer, _length) > 0 ? true : false;
}
extern bool EisCom_SendPacket(uint8_t _opcode, uint8_t* _data, uint16_t _length) {
    uint8_t tx_buffer[_length + sizeof(PK_HEADERt) + sizeof(PK_TAILt)];
    int32_t tx_len = PK_Make(tx_buffer, _opcode, _data, _length);
    return EisCom_Send(tx_buffer, tx_len);
}


//############################################################# 수신 관련


/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
//############################################################# end Manage
















//
//
//#include "Siul2_Port_Ip.h"
//#include "Siul2_Dio_Ip.h"
//#include "../board/Can.h"
//
//#include "../board/Uart.h"
//#include "_RingBuffer.h"
//#include "App_Analog_sensing.h"
//#include "App_CANRx.h"
//#include "App_sensor_batt.h"
//#include "App_SOC.h"
//
///*
// * In
// *
// * 				Ready	Busy	Success
// *	Boot Comple		H		L		L
// *	Meas Start		H		H		L
// *	Meas Comple		H		H		H
// *					H		L		H(Short time)
// */
//
//#define EIS_CONTROL_INSTR_CANCEL 				0xB0
//#define EIS_CONTROL_INSTR_START 				0xB1
//#define EIS_CONTROL_INSTR_DATA_RECEIVE 			0xB2
//#define EIS_CONTROL_INSTR_MEASUREMENT_DONE 		0xB3
//
//uint8_t fEisProg = 0;
//
//
//bool EIS_ON = 0;
//
//
//#pragma pack(push, 1)
//typedef struct {
//    uint16 voltage;     // battery pack volt
//    float temperature; // battery pack temp
//    uint16 _Soc;
//} BatteryPackData;
//#pragma pack(pop)
//
//typedef struct {
//    float Rst;
//    float Rct;
//} DataPoint;
//
//void ProcessUartEISData(void)
//{
//    uint8_t receivedData;
//    uint8_t commandBuffer[BUFFER_SIZE];
//    uint8_t dataIndex = 0;
//
//    // Check if there is data in the buffer
//    while (!_RingBuffer_IsEmpty(&uartBuffer)) {
//        // Dequeue data from the buffer
//        receivedData = _RingBuffer_Dequeue(&uartBuffer);
//
//        // Check for command delimiter (e.g., ':')
//        if (receivedData == ':') {
//            // Process the command
//            // Example: Print the received command
//            commandBuffer[dataIndex] = '\0'; // Null-terminate the command string
//            //printf("Received command: %s\n", commandBuffer);
//            // Reset command buffer index
//            dataIndex = 0;
//        } else {
//            // Add data to the command buffer
//            if (dataIndex < BUFFER_SIZE - 1) {
//                commandBuffer[dataIndex++] = receivedData;
//            } else {
//                // Buffer overflow, discard the data
//            }
//        }
//    }
//}
//
//
//void ProcessUart_Start_EIS(const BatteryPackData* batteryData)
//{
//    // Calculate CRC
//    uint16_t crc;
//
//    // Calculate dataSize dynamically based on the size of the batteryData
//    uint16_t dataSize = sizeof(*batteryData); // 11: STX(1) + Length(2) + MessageType(1) + Data + CRC(2)
//
//    // Calculate frame size based on dataSize
//    uint16_t frameSize = dataSize + 6; // dataSize + STX(1) + Length(2) + CRC(2) + ETX(1)
//    uint8_t frame[frameSize];
//
//    frame[0] = 0x02; // STX
//    frame[1] = (frameSize-1) & 0xFF; // Length low byte
//    frame[2] = ((frameSize-1) >> 8) & 0xFF; // Length high byte
//    frame[3] = EIS_CONTROL_INSTR_START; // Message type 0x01
//
//    // Add battery voltage and temperature, this is not changeable in the code
//    const uint8_t* dataPtr = (const uint8_t*)batteryData;
//
//    for (uint16_t i = 0; i < sizeof(*batteryData); ++i) {
//        frame[4 + i] = dataPtr[i];
//    }
//
//    // Add CRC
//    crc = CRC16_modbus(frame, 1, frameSize - 3); // 2: STX and size(- 1)
//    frame[frameSize - 2] = crc & 0xFF; // CRC low byte
//    frame[frameSize - 1] = (crc >> 8) & 0xFF; // CRC high byte
//
//    // Send data frame through UART0
//    //UartEIS_SendBuffer(frame, frameSize);
//
//    UartEIS_SendBuffer(frame, frameSize);
//}
///*
//void parseDataFrameFromRingBuffer(RingBuffer *buffer) {
//    DataFrame frame;
//
//    while (buffer->size > 0) {
//        frame.start_byte = popFromRingBuffer(buffer);
//        frame.length = popFromRingBuffer(buffer);
//        frame.length |= (popFromRingBuffer(buffer) << 8);
//        frame.frame_type = popFromRingBuffer(buffer);
//        for (int i = 0; i < frame.length; i++) {
//            frame.data[i] = popFromRingBuffer(buffer);
//        }
//        frame.crc = popFromRingBuffer(buffer);
//        frame.crc |= (popFromRingBuffer(buffer) << 8);
//
//        for (int i = 0; i < frame.length; i++) {
//        }
//    }
//}
//*/
//void App_EIS(void)
//{
//    BatteryPackData batteryData;
//    batteryData.voltage = App_KL30B_read(); //factor 0.01
//    batteryData.temperature = App_Temperature_read_33771_Avg();
//    batteryData._Soc = ReadSOC()*1000;
//
//    if (Read_EISComm() | fEisProg) {
////        fEisProg = 1;
//        //Checking the boot complete state
//        //if (!read_EIS_SUCCESS() && !read_EIS_BUSY() && read_EIS_READY()) {
//        if (!read_EIS_BUSY() && read_EIS_READY()&&(fEisProg==1)) {
//            ProcessUart_Start_EIS(&batteryData);
//            fEisProg=2;
//        }
//        else if (!read_EIS_SUCCESS() && read_EIS_BUSY() && read_EIS_READY()) {
//        }
//        else if (read_EIS_SUCCESS() && read_EIS_BUSY() && read_EIS_READY()) {
//        	//Ready to data read
//        	fEisProg = 0;
//        }
//        else {
//            // Handle the case when conditions are not met
//        }
//    }
//    else {
//        // Handle the case when Read_EISComm() or fEisProg is false
//    }
//
//}
