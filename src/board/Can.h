/**
 * @file       Can.h
 * @brief      Can 통신 관련
 * @author     HDC
 * @note       CAN2.0 B
 * @date       2023.05.03 최초
 * @change
 *             2023.05.03
*/
#pragma once
#include "../_global.h"


/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define CAN_PC_SIZE        MAX_PACKET_SIZE  //
#define CAN_PC_ID_COMMON   0x17018000       //CAN 공통 처리 ID   //0x17 공통, 01 - EIS, 02 - EIS, 8 - 공통처리 프로토콜 의미
#define CAN_PC_ID_BASE     0x17010000
#define CAN_PC_ID_CALC(_id)   (CAN_PC_ID_BASE + _id)   //PC 전송 ID


/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
//############################################## CAN PC
extern bool CanPC_Init(uint8 _inst);
extern int CanPC_SetFilter(uint8 _idx, uint32 _id, uint32 _mask);
extern int CanPC_Start(void);
extern int CanPC_Stop(void);
extern int CanPC_SendBuffer(uint32 _can_id, uint8* _data, uint32 _len);
//############################################## PC 처리
extern int16_t CanPC_DataIsRx(uint8_t* _rxbuffer);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_CAN(void);
#endif


