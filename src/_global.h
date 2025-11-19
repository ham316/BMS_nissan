/**
 * @file       _global.h
 * @brief      공통 전역 함수들
 * @author     HDC
 * @note
 * @date       2021.07.15
 * @change     2021.12.20 최초
 *             
*/
#pragma once

#include "_common/_include.h"
#include "_config/_include.h"

#if ENABLE_OS
	#include "cmsis_os.h"
	/* #### 기본 FreeRTOS 가져다가 씀 */
	#include "FreeRTOS.h"
	#include "task.h"
	#include "semphr.h"
#endif
/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#include "_type/_include.h"
#include "StandardTypes.h"

typedef StatusType  status_t;

#pragma pack(push, 1)
//typedef union _PK_BUFFERt
//{
//	struct {
//		PK_MASTERt   master;
//		uint16_t     __reserved1[72];
//		PK_FLASH     flashset;
//	}data;
//	uint16 Buffer[1024 * 4];
//}PK_BUFFERt;

typedef struct _PK_BUFFERt
{
	PK_MASTERt   master;
	PK_FLASH     flashset;
}PK_BUFFERt;
#pragma pack(pop)
extern PK_BUFFERt ga_pkStore;

typedef enum /* 보드 타입 정의 */
{
    E_BOARD_NONE         = 0xFF,

	E_BOARD_EIS_TEST     = 0,
	E_BOARD_BMS_TEST	 = 1,
}E_BOARD;



/* ####################################### 패킷 정의 전역으로 빼서 저장 및 관리에서 같이 쓴다. */
#pragma pack(push, 1)
typedef struct _DATA_INFOt
{
	uint8 __reserved;
}DATA_INFOt;

/* EEPROM 저장 정보. 유지되어야 한다. 10초에 한번씩 저장 */
typedef struct _CONFIG_INFOt
{
	uint32  init_check;       /* (4) */

	uint16  __reserved_tail;  /* (2) */
	uint16  crc;              /* (2)  //modbus crc16 */
}CONFIG_INFOt;
#pragma pack(pop)

typedef struct _ST_TRIGGERt {
    uint8 __r0 : 1;  /* bit0 */
    uint8 __r1 : 1;  /* bit1 */
    uint8 __r2 : 1;  /* bit2 */
    uint8 __r3 : 1;  /* bit3 */
    uint8 __r4 : 1;  /* bit4 */
    uint8 __r5 : 1;  /* bit5 */
    uint8 __r6 : 1;  /* bit6 */
    uint8 __r7 : 1;  /* bit7 */
} ST_TRIGGERt;

typedef struct _GLOBALt {
	uint8_t   board_type;         /* 어떤 종류의 보드인지 구분 */
	uint8     device_id;


	uint32_t  ticklast_comm_can1;   //마지막 통신 성공 시간 //릴레이 명령으로 판단
	uint32_t  ticklast_comm_spi;    //마지막 전체 통신 성공 시간

	float     Qstd;                 //전체 용량 Ah
	float     CT_max;               //CT 센서 용량
	float     CT_scale;             //       범위
	float     CT_idleTH;            //CT 충전, 방전, idle 판단 조건

	/* ----- */
    volatile uint32 tick_update;   /* 0???꾨땲�???�뜲??�듃 ??�뻾 以묒????5?�덉???吏�??�㈃ ?�?�� ?�?꾩븘??泥섎?? */
    union {
        ST_TRIGGERt kind;
        uint8 allchkeck;  /* ?꾩껜 ?�덇�?붾굹 ?�?��?? */
    } trigger;
} GLOBALt;


/* ------------------------------------------------------------------------ 노출 변수 (Global variable) */
extern GLOBALt      ga_Global;       /* 프로그램 자체적으로 사용할 전체 정보들 */
extern DATA_INFOt   ga_Data;         /* 전역으로 관리하는 1회 측정 데이터 관련 */
extern CONFIG_INFOt ga_Config;       /* 전역으로 관리하는 설정 데이터 */


/* ------------------------------------------------------------------------ 노출 함수 선언 (Global Function) */
extern void Global_Init(void);
extern void Global_UseSettingRefresh(void);

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
/* ############################################################# etc 기타 등등 */
extern void Global_Assert(bool _condition);

/* ############################################################# system tick */
extern void Systick_Init(void);
extern void Systick_DeInit(void);
extern uint32 Systick_Get(void);
extern void Systick_Delay(uint32 _delay);

extern volatile bool Task10msFlag;
extern volatile bool Task50msFlag;
extern volatile bool Task100msFlag;
extern volatile bool Task1000msFlag;

extern volatile bool Task10msOffsetFlag;
extern volatile bool Task50msOffsetFlag;
extern volatile bool Task100msOffsetFlag;
