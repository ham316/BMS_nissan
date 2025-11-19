/**
 * @file       App_Can.h
 * @brief      CAN 관련
 * @author     HDC
 * @note
 * @date       2024.09.04
 * @change     2024.09.04 최초 생성
*/
#pragma once
#include "../_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
typedef enum _E_MBOX_IDX
{
	/* ## TX */
	E_MBOX_IDX_TX = 0,
	/* ## RX */
	E_MBOX_IDX_FET_CTRL = 1,
	E_MBOX_IDX_BALANCE_CTRL,
	E_MBOX_IDX_POWER_CTRL,
	E_MBOX_IDX_SOC_WRITE,
	E_MBOX_IDX_EIS_CTRL,
	E_MBOX_IDX_SBC_Deb_CTRL,
	E_MBOX_IDX_CLEAR_CTRL,

	E_MBOX_IDX_COUNT,
	/* cf> 10부터는 board쪽 드라이버에서 사용 */
}E_MBOX_IDX;

typedef enum _E_CAN_ID
{
	/* ## BMS -> 상위 */
	E_CAN_ID_VERSION          = 0x10,
	E_CAN_ID_STATUS           = 0x11,
	E_CAN_ID_DIAGNOSIS        = 0x12,
	E_CAN_ID_CELL_T           = 0x13,
	E_CAN_ID_TEMPER           = 0x14,
	E_CAN_ID_CELL_V           = 0x15,
	E_CAN_ID_CURRENT          = 0x16,
	E_CAN_ID_PACK_V1          = 0x17,
	E_CAN_ID_PACK_V2          = 0x18,
	E_CAN_ID_BALANCE_STATUS   = 0x19,
	E_CAN_ID_CAPACITY         = 0x1A,
	E_CAN_ID_EIS_STATUS       = 0x1B,
	E_CAN_ID_CONDITION1       = 0x1C,
	E_CAN_ID_CONDITION2       = 0x1D,
	E_CAN_ID_IO_STATUS        = 0x1E,

	/* ## BMS <- 상위 */
	E_CAN_ID_FET_CTRL         = 0x21,
	E_CAN_ID_BALANCE_CTRL     = 0x22,
	E_CAN_ID_POWER_CTRL       = 0x23,
	E_CAN_ID_SOC_WRITE        = 0x24,
	E_CAN_ID_EIS_CTRL         = 0x25,
	E_CAN_ID_SBC_Deb_CTRL     = 0x26,
	E_CAN_ID_Clear_CTRL	      = 0x27,

	/* ## BMS -> 상위 (EIS 관련) */
    E_CAN_ID_EIS_MEASURE_RES1 = 0x30,
    E_CAN_ID_EIS_MEASURE_RES2 = 0x31,
    E_CAN_ID_EIS_MEASURE_RES3 = 0x32,
    E_CAN_ID_EIS_MEASURE_RES4 = 0x33,
    E_CAN_ID_EIS_MEASURE_RES5 = 0x34,
    E_CAN_ID_EIS_RESULT_RES1  = 0x35,
    E_CAN_ID_EIS_RESULT_RES2  = 0x36,
    E_CAN_ID_EIS_RESULT_RES3  = 0x37,
    E_CAN_ID_EIS_RESULT_RES4  = 0x38
}E_CAN_ID;

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool AppCan_Init(uint8 _inst);

extern void AppCan_TxProcess(void);
extern void AppCan_RxProcess(void);
extern bool AppCan_Send(uint32 _id, uint8* _pdata, uint8 _len);

//#define CAN_RX_MESSAGE_FET_POWER_ON_COMMAND_BIT_MASK 0x02
//#define CAN_RX_MESSAGE_FET_POWER_ON_COMMAND_BIT_NEGATIVE_MASK 0xFD
//
//#define CAN_RX_MESSAGE_FET_POWER_OFF_COMMAND_BIT_MASK 0x01
//#define CAN_RX_MESSAGE_FET_POWER_OFF_COMMAND_BIT_NEGATIVE_MASK 0xFE
//
//#define CAN_RX_MESSAGE_FET_POWER_DISCHARGE_ON_COMMAND_BIT_MASK 0x08
//#define CAN_RX_MESSAGE_FET_POWER_DISCHARGE_ON_COMMAND_BIT_NEGATIVE_MASK 0xF7
//
//#define CAN_RX_MESSAGE_FET_POWER_DISCHARGE_OFF_COMMAND_BIT_MASK 0x04
//#define CAN_RX_MESSAGE_FET_POWER_DISCHARGE_OFF_COMMAND_BIT_NEGATIVE_MASK 0xFB
//
//#define CAN_RX_MESSAGE_FET_POWER_CHARGE_ON_COMMAND_BIT_MASK 0x20
//#define CAN_RX_MESSAGE_FET_POWER_CHARGE_ON_COMMAND_BIT_NEGATIVE_MASK 0xDF
//
//#define CAN_RX_MESSAGE_FET_POWER_CHARGE_OFF_COMMAND_BIT_MASK 0x10
//#define CAN_RX_MESSAGE_FET_POWER_CHARGE_OFF_COMMAND_BIT_NEGATIVE_MASK 0xEF

/* ############################################################# */
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#if PRINT_MANAGER
extern char MNG_AppCan(void);
#endif


