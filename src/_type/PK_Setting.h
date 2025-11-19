/**
 * @file       PK_Setting.h
 * @brief      설정 관련 패킷
 * @author     HDC
 * @note
 * @date       2024.11
 * @change
 *             
*/
#pragma once
#include "../_common/my_type.h"
#include "PK_Eis.h"

typedef enum _E_TABLE
{
	ETB_OCV = 0,           /* OCV 테이블 */
	ETB_NTC,               /* NTC 온도센서 */

	ETB_COUNT
}E_TABLE;

typedef enum _E_PACK_OFFSET
{
	EPACK_C1 = 0,
	EPACK_C2,
	EPACK_C3,
	EPACK_C4,
	EPACK_C_STACK_V,
	EPACK_CURRENT1,
	EPACK_KL30L,
	EPACK_KL30B,
	EPACK_T1,      /* 셀온도 33772 */
	EPACK_T2,
	EPACK_FET_T,   /* FET 온도 */
	EPACK_DC_R,
	EPACK_AC_R,
	EPACK_SOC_A,
	EPACK_SOC,
	EPACK_SOH,

	EPACK_COUNT
}E_PACK_OFFSET;

#pragma pack(push, 1)

typedef struct _S16TH_2t
{
	int16_t  fault1;
	uint16_t ms100_f1;
	int16_t  fault2;
	uint16_t ms100_f2;
}S16TH_2t;
typedef struct _S16TH_1t
{
	int16_t  fault1;
	int16_t  fault2;
	uint16_t ms100;
}S16TH_1t;
typedef struct _S16CONTH_2t
{
	S16TH_2t   detection;
	S16TH_1t   release;
}S16CONTH_2t;

typedef struct _U16TH_2t
{
	uint16_t  fault1;
	uint16_t  ms100_f1;
	uint16_t  fault2;
	uint16_t  ms100_f2;
}U16TH_2t;
typedef struct _U16TH_1t
{
	uint16_t  fault1;
	uint16_t  fault2;
	uint16_t  ms100;
}U16TH_1t;
typedef struct _U16CONTH_2t
{
	U16TH_2t    detection;
	U16TH_1t    release;
}U16CONTH_2t;

typedef struct _S32TH_2t
{
	int32_t  fault1;
	uint16_t ms100_f1;
	int32_t  fault2;
	uint16_t ms100_f2;
}S32TH_2t;
typedef struct _S32TH_1t
{
	int32_t  fault1;
	int32_t  fault2;
	uint16_t ms100;
}S32TH_1t;
typedef struct _S32CONTH_2t
{
	S32TH_2t   detection;
	S32TH_1t   release;
}S32CONTH_2t;

typedef struct _CHECK_THRESHOLD_F2t
{
	U16CONTH_2t pack_OV[4];
	U16CONTH_2t pack_UV_H[4];   /* IG-High */
	U16CONTH_2t pack_UV_L[5];   /* IG-Low */
	S32CONTH_2t pack_OC[7];     /* 충전 - Over current */
	S32CONTH_2t pack_UC[7];     /* 방전 - Over current */
	S16CONTH_2t pack_OT;
	S16CONTH_2t pack_UT;
	U16CONTH_2t cell_OV[4];
	U16CONTH_2t cell_UV_H[4];   /* IG-High */
	U16CONTH_2t cell_UV_L[5];   /* IG-Low */
	U16CONTH_2t diff_V;
	U16CONTH_2t diff_Vsoc;      /* SOC95% 이상 or 5% 이하 */
	S16CONTH_2t diff_T;

	S16CONTH_2t fet_OT;
	S16CONTH_2t DC_R;
	S16CONTH_2t AC_R;
	S16CONTH_2t SOC_A;
	S16CONTH_2t SOC;
	S16CONTH_2t SOH;
}CHECK_THRESHOLD_F2t;


/*#################################################################################################*/
typedef struct _UTH_F0_TIMEt
{
	uint8_t  warning;
	uint8_t  fault1;
	uint8_t  fault2;
	uint8_t  __reserved;
}UTH_F0_TIMEt;

typedef struct _USE_DEV2t {
	uint16_t Eis1                      : 1;
	uint16_t __reserved                : 15;  /* 1 ~ 15 */
} USE_DEV2t;
typedef struct _USE_DEV3t {
	uint32_t pack_OV                   : 1;
	uint32_t pack_UV                   : 1;
	uint32_t pack_OC                   : 1;
	uint32_t pack_UC                   : 1;
	uint32_t pack_OT                   : 1;
	uint32_t pack_UT                   : 1;
	uint32_t cell_OV                   : 1;
	uint32_t cell_UV                   : 1;
	uint32_t Imbalance_V               : 1;
	uint32_t Imbalance_T               : 1;

	uint32_t Fet_OT                    : 1;
	uint32_t DC_R_Over                 : 1;
	uint32_t AC_R_Over                 : 1;
	uint32_t SOC_A_Over                : 1;
	uint32_t SOC_Over                  : 1;
	uint32_t SOC_Under                 : 1;
	uint32_t SOH_Under                 : 1;

	uint32_t pack_PowerOver            : 1;
	uint32_t pack_PowerUnder           : 1;
	uint32_t pack_PeakOver             : 1;
	uint32_t pack_PeakUnder            : 1;
	uint32_t CellBalancing             : 2;
	uint32_t __reserved                : 9;
} USE_DEV3t;
typedef struct _USE_DEV4t {
	uint16_t SOH_Calc                  : 1;
	uint16_t SOC_Calc                  : 1;
	uint16_t __reserved                : 14;  /* 4 ~ 15 */
} USE_DEV4t;
/*#################################################################################################*/


typedef struct _PK_SETTINGt
{
	/* #CAN - 8 byte count 8단위 1개 [합: 8] */
	uint8_t   __reserved_1[8];

	/* #CAN - 8 byte count 8단위 1개 [합: 16] */
	USE_DEV2t UseDevice;              /* 2 */
	USE_DEV3t UseDetection;           /* 4 */
	USE_DEV4t UseFunction;            /* 2 */

	/* #CAN - 8 byte count 8단위 1개 [합: 24] */
	uint16_t CTSensor_max;
	uint8_t  CTSensor_scale;
	uint8_t  PreChargingSecond;        /* 1 ~ 100 s */
	uint8_t   __reserved_ct[4];

	/* #CAN - 8 byte count 8단위 1개 [합: 32] */
	uint16_t PackCapacity;             /* 100.00 Ah                   */
	uint16_t SOC_ResetPercent;         /* 80.00%                      */
	int16_t  CTSensorIdleTH;           /* -200.00 ~ +200.00mA         */
	uint8_t  SOC_ResetWaitDelayMin;    /* 120분 - 2시간                 */
	uint8_t  SOC_VcalCalcGapPercent;   /* 3%                          */

	/* #CAN - 8 byte count 8단위 1개 [합: 40] */
	uint16_t SOH_ResetPercent;         /* 100.00%                     */
	uint8_t  __reserved_2[6];

	/* #CAN - 8 byte count 8단위 1개 [합: 48] */
	uint8_t  __reserved_3[8];

	/* #CAN - 8 byte count 8단위 1개 [합: 56] */
	int16_t  Heater_OnTemperature;
	int16_t  Heater_OffTemperature;
	uint8_t  __reserved_heater[4];

	/* #CAN - 8 byte count 8단위 1개 [합: 64] */
	uint8_t  CellBalancing_StartDelta_mv;
	uint8_t  CellBalancing_Interval;
	uint16_t CellBalancing_LimitChargingV;
	uint16_t CellBalancing_StartV;
	uint8_t  CellBalancing_LimitTemperature;
	uint8_t  __reserved_cellbalancing;

	/* #CAN - 8 byte count 8단위 1개 [합: 72] */
	UTH_F0_TIMEt CommSPI;                   /* 4 */
	UTH_F0_TIMEt CommCAN;                   /* 4 */

	CHECK_THRESHOLD_F2t ThF2;
}PK_SETTINGt;

typedef struct _TB_HEADt {
	uint8_t  xlen;  /* col */
	uint8_t  ylen;  /* row */
	uint16_t __reserved;
} TB_HEADt;

/* #### 최대 32K Data FLASH 중에 현재 uint16 * 4K = 8K로 제한되어 있다. */
/* cf> 128byte 단위 패딩 맞추어 준다. 바로 저장 할것이므로. */
typedef struct _PK_FLASH
{                                   /* -byte */
	uint32_t    init_check;         /*    4 */
	PK_SETTINGt Setting;            /*  288 */
                                    /*  */
	TB_HEADt tb_heads[2];           /*   8 */
	byte     tb_reserved0[64];
	float    tb_NTC[141];           /*  564  //-50 ~ 90 도  (1 도 단위) */
	float    tb_OCV[22][8];         /*  704  //0 ~ 100 %   (5 % 단위) */

	byte     tb_reserved1[80 * 4];
	byte     tb_reserved2[384];
	byte     tb_reserved3[88 * 5];
	byte     tb_reserved4[358];     /* 패딩 4096 맞춤 */

	float    PackOffset[20][4];     /*  320   //20개 pack - offset1, offset2 */

	uint16_t    __pading[14];       /* 128byte 패딩 처리 */
	uint16_t    __reserved;         /* 32bit 패딩 */
	uint16_t    crc;
}PK_FLASH;

typedef struct _ETB_INFOt           /* 테이블 성정 유지 */
{
	uint8_t   kind;
	uint16_t  pk_size;
	TB_HEADt  head;
}ETB_INFOt;
#pragma pack(pop)



/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern ETB_INFOt ga_ETB[ETB_COUNT];   /* 원본 사이즈등 정보 유지 */
extern void PKSet_Init(PK_FLASH* _pdt, bool _isloadDefault);


/* ######################################################################### 공통 처리 (배열 넣고 빼기) */
/* 소수점 4자리 설정예> Get() - _scale: 10000, Set() - _scale: 0.0001 */
/* ##### 1차원 */
extern void TB0F_GetU16_All(float* _pbase, int _ylen, uint32_t _scale, uint16_t* _pdst);
extern void TB0F_SetU16_All(float* _pbase, int _ylen, float _scale, uint16_t* _pdst);
/* ##### 2차원 (row:0, col:0은 사용안함, col 헤더 + row 헤더 존재) */
extern void TB2F_GetS32_All(float* _pbase, int _xlen, int _ylen, uint32_t _yscale, uint32_t _xscale, int32_t* _pdst);
extern void TB2F_SetS32_All(float* _pbase, int _xlen, int _ylen, float _yscale, float _xscale, int32_t* _pdst);


/* ######################################################################### 공통 처리 */


