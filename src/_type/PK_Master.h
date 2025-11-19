/**
 * @file       PK_Master.h
 * @brief      Master BMS 타입
 * @author     HDC
 * @note
 * @date       2024.11
 * @change
 *             
*/
#pragma once

#pragma pack(push, 1)
typedef union _PK_FET_CTRLt
{
	struct {
		uint8_t power_off      : 1;
		uint8_t power_on       : 1;
		uint8_t discharge_off  : 1;
		uint8_t discharge_on   : 1;
		uint8_t charge_off     : 1;
		uint8_t charge_on      : 1;
		uint8_t __reserved     : 2;
	}val;
	uint8_t _value;
}PK_FET_CTRLt;

typedef struct _PK_SLEEP_CTRLt
{
	struct {
		uint8_t KL30B_on     : 1;    /* 1 - ON, 0 - OFF */
		uint8_t sleep_req    : 1;
		uint8_t __reserved   : 6;
	}ctrl;
	uint32_t time;
}PK_SLEEP_CTRLt;

typedef struct _PK_SBC_CTRLt
{
	uint8_t SBC_Run_Signal 	: 1;
	uint8_t SBC_Stanby     	: 1;    //1 - ON, 0 - OFF
	uint8_t SBC_WD_Disable 	: 1;
	uint8_t SBC_SW_Refresh 	: 1;
	uint8_t PTC_ON 			: 1;
	uint8_t __reserved   : 3;
}PK_SBC_CTRLt;

typedef struct _PK_Clear_CTRLt
{
	uint8_t diag_cmd_clear 	: 1;
	uint8_t diag_force_clear: 1;    //1 - ON, 0 - OFF
	uint8_t __reserved   : 6;
}PK_Clear_CTRLt;

typedef struct _PK_EIS_CTRLt
{
	uint8_t start      : 2;      /* 0x2 - start */
	uint8_t stop       : 2;      /* 0x2 - stop */
	uint8_t ping       : 1;
	uint8_t cancle     : 1;
	uint8_t measure    : 1;
	uint8_t __reserved : 1;
}PK_EIS_CTRLt;

typedef struct _PK_DIAG_ITEM1t
{
		uint32_t fet0     : 1;
		uint32_t fet1     : 1;
		uint32_t pack_OV  : 2;
		uint32_t pack_UV  : 2;
		uint32_t pack_OC  : 2;
		uint32_t pack_UC  : 2;
		uint32_t pack_OT  : 2;
		uint32_t pack_UT  : 2;

		uint32_t cell_OV  : 2;
		uint32_t cell_UV  : 2;
		uint32_t diff_V   : 2;
		uint32_t diff_T   : 2;
		uint32_t fet_OT   : 2;

		uint32_t __reserved : 8;
}PK_DIAG_ITEM1t;

typedef struct _PK_DIAG_ITEM2t
{
		uint16_t DC_R     : 2;
		uint16_t AC_R     : 2;
		uint16_t SOC_A    : 2;  /* SOC 정확도 */
		uint16_t SOC      : 2;
		uint16_t SOH      : 2;
		uint16_t __reserved : 6;
}PK_DIAG_ITEM2t;

typedef struct _PK_MASTERt
{
	/* #CAN - 0x10 */
	struct {
		uint8_t major;
		uint8_t minor;
		uint8_t patch;
	}Version;
	uint8_t __reserved10[5];

	/* #CAN - 0x11 */
	struct {
		uint8_t IG;               /* 이그니션 상태 */
		uint8_t CmdClear;         /* 1 이면 UDS Cmd Clear 명령 상태 */
		uint8_t __reserved[6];
	}Status;

	/* #CAN - 0x12 */
	struct {
		union
		{
			PK_DIAG_ITEM1t Error;
			uint32_t _value;
		}Status1;
		union
		{
			PK_DIAG_ITEM2t Error;
			uint16_t _value;
		}Status2;
		uint8_t ErrorLevel;
		uint8_t __reserved;
	}Diagnosis;

	/* #CAN - 0x12_서브로 가지는 정보 */

	/* #CAN - 0x13 */
	struct {
		int16_t t0;
		int16_t t1;
		int16_t t2;
		int16_t t3;
	}Cell_T;
//	uint8_t __reserved13[4];

	/* #CAN - 0x13_서브 */
	int16_t ct_max;      /* 온도 max */
	int16_t ct_min;
	int16_t ct_avg;
	uint8_t __reserved13_1[2];

	/* #CAN - 0x14 */
	struct {
		int16_t  fet;
		int16_t  __reserved;
		int16_t  bmic;
	}Temper;
	uint8_t __reserved14[2];

	/* #CAN - 0x15 */
	union
	{
		struct {
			uint16_t c0;
			uint16_t c1;
			uint16_t c2;
			uint16_t c3;
		}val;
		uint16_t _values[4];
	}Cell_V;

	/* #CAN - 0x15_서브 */
	uint16_t cv_max;      /* 셀전압 max */
	uint16_t cv_min;
	uint16_t cv_avg;
	uint8_t __reserved15_1[2];

	/* #CAN - 0x16 */
	struct {
		int32_t First;
	}Current;
	uint8_t __reserved16[4];

	/* #CAN - 0x17 */
	struct {
		uint16_t CellStack;
	}Pack_V1;
	uint8_t __reserved17[6];

	/* #CAN - 0x18 */
	struct {
		uint16_t KL30;
		uint16_t KL30B;
	}Pack_V2;
	uint8_t __reserved18[4];

	/* #CAN - 0x19 */
	union
	{
		struct {
			uint16_t c0          : 1;
			uint16_t c1          : 1;
			uint16_t __reserved1 : 2;
			uint16_t c2          : 1;
			uint16_t c3          : 1;
			uint16_t __reserved2 : 10;
		}val;
		uint16_t _value;
	}BalanceStatus;
	uint8_t __reserved19[6];

	/* #CAN - 0x1A - batt usage */
	struct {
		uint32_t charge;                   /* 0.1 Ah단위 */
		uint32_t discharge;                /* 0.1 Ah단위 */
	}Capacity;

	/* #CAN - 0x1B */
	union
	{
		struct {
			uint8_t busy       : 1;
			uint8_t ready      : 1;
			uint8_t success    : 1;
			uint8_t __reserved : 1;
		}val;
		uint8_t _value;
	}EisStatus;
	uint8_t __reserved1B[7];

	/* #CAN - 0x1C */
	struct {
		int32_t CoulombCounting;
		int16_t SOC;    /* x0.01 (100.00 %) */
		int16_t SOH;    /* x0.01 (100.00 %) */
	}Condition1;

	/* #CAN - 0x1D */
	struct {
		int16_t DC_R;   /* x0.01 (100.00 mΩ) */
		int16_t AC_R;   /* x0.01 (100.00 mΩ) */
		int16_t SOC_A;  /* x0.01 (100.00 %) */
		int16_t __reserved;
	}Condition2;

	/* #CAN - 0x1E */
	struct {
		uint16_t fet_EN     : 1;
		uint16_t fet_inA    : 1;
		uint16_t fet_inB    : 1;
		uint16_t fet_INT    : 1;
		uint16_t fet_DG1    : 1;
		uint16_t fet_DG2    : 1;
		uint16_t KL30B_PC   : 1;
		uint16_t __reserved : 9;
	}IoStatus;
	uint8_t __reserved1E[6];
}PK_MASTERt;

typedef struct {
    uint16_t delta_cell_mv;    				 // mV * 1000
    int16_t current_100ma;     				 // (A + 300) * 10
    uint8_t temp_encoded;      				 // temp + 35
    uint8_t upper_limit_10mv;   			 // (V - 12.0) * 10
    uint8_t dis_sw 				: 1;
    uint8_t alert 				: 2;
    uint8_t soc;
    uint8_t chg_flag 			: 1;
    uint8_t chg_sw 				: 1;
} CAN_LIB_G1001_t;

typedef struct {
    uint16_t Pack_status		:3;    				 //
    int16_t Storage_SOC;     				 //
} CAN_LIB_G1002_t;

typedef struct {
    uint16_t Pack_Voltage;    				 //
} CAN_LIB_G1003_t;

#pragma pack(pop)
