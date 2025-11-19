/*
 * App_Diag.c
 *
 *  Created on: 2023. 8. 11.
 *      Author: USER
 */
#include "App_Diag.h"
#include "Platform_Types.h"
#include "App_Analog_sensing.h"
#include "App_Analog_sensing.h"
#include "App_FetCntl.h"
#include "App_sensor_batt.h"
#include "App_Sysmode.h"

#define USE_FAULT_LEVEL_TABLE             (0)     /* 구현하다 중단됨 2024-11-15  현재 필요하지 않음 */


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
typedef enum _E_CTRL_FET
{
	E_CTRL_FET_NONE = 0,
	E_CTRL_FET_CHARGE,
	E_CTRL_FET_DISCHARGE,
	E_CTRL_FET_ALL,
}E_CTRL_FET;

typedef struct _CHECK_TIME_F2t
{
	/* detec> 0.fault1, 1.fault2(error), clear> 2.fault1, 3.fault2(error) */
	uint32_t pack_OV[4][4];
	uint32_t pack_UV_H[4][4]; /* IG-High */
	uint32_t pack_UV_L[5][4];
	uint32_t pack_OC[7][4];   /* 충전 - Over current */
	uint32_t pack_UC[7][4];   /* 방전 - Over current */
	uint32_t pack_OT[4];
	uint32_t pack_UT[4];
	uint32_t cell_OV[4][4];
	uint32_t cell_UV_H[4][4]; /* IG-High */
	uint32_t cell_UV_L[5][4];
	/* detec> 0.warning, 1.fault1, clear> 2.warning, 3.fault1 */
	uint32_t diff_T[4];
	uint32_t diff_V[4];
	uint32_t diff_Vsoc[4];

	/* detec> 0.fault1, 1.fault2(error), clear> 2.fault1, 3.fault2(error) */
	uint32_t fet_OT[4];
	uint32_t DC_R[4];    /* ERROR 단일 */
	uint32_t AC_R[4];    /* ERROR 단일 */
	uint32_t SOC_A[4];
	uint32_t SOC[4];
	uint32_t SOH[4];     /* ERROR 단일 */
}CHECK_TIME_F2t;

typedef struct _CHECK_DIAGNOSISt{
	uint8_t pack_OV[4];       /* V */
	uint8_t pack_UV_H[4];     /* V */
	uint8_t pack_UV_L[5];     /* V */
	uint8_t pack_OC[7];       /* 충전 (Over Current) */
	uint8_t pack_UC[7];       /* 방전 (Over Current) */
	uint8_t pack_OT;          /*  */
	uint8_t pack_UT;          /*  */
	uint8_t cell_OV[4];       /*  */
	uint8_t cell_UV_H[4];     /*  */
	uint8_t cell_UV_L[5];     /*  */
	uint8_t diff_V;
	uint8_t diff_Vsoc;
	uint8_t diff_T;

	uint8_t fet_OT;
	uint8_t DC_R;
	uint8_t AC_R;
	uint8_t SOC_A;
	uint8_t SOC;
	uint8_t SOH;
}CHECK_DIAGNOSISt;

typedef struct _CHECK_DIAGNOSISt_temp{
	uint8_t pack_limit_soc[4];       /* % */
}CHECK_DIAGNOSISt_temp;

static CHECK_DIAGNOSISt g_Diag;
static CHECK_DIAGNOSISt_temp g_Diag_temp;
static CHECK_TIME_F2t   g_TimeF2t;

#if USE_FAULT_LEVEL_TABLE
static const uint8_t gtb_ERROR[20][4] = {
	   /* --normal---warring----fault----error */
	     {     0,      0,        4,       7  }    /* ID 001 (pack_OV) */
	   , {     0,      0,        4,       6  }    /* ID 002 (pack_UV) */
	   , {     0,      0,        5,       7  }    /* ID 003 (cell_OV) */
	   , {     0,      0,        4,       6  }    /* ID 004 (cell_UV) */
	   , {     0,      0,        5,       7  }    /* ID 005 (pack_OC) */
	   , {     0,      0,        4,       8  }    /* ID 006 (pack_UC) */
	   , {     0,      0,        5,       7  }    /* ID 007 (pack_OT) */
	   , {     0,      0,        5,       7  }    /* ID 008 (pack_UT) */
	   , {     0,      2,        3,       0  }    /* ID 009 (diff_T) */
	   , {     0,      2,        3,       0  }    /* ID 010 (diff_V) */
	   , {     0,      0,        0,       6  }    /* ID 011 (--Switch failure) */
	   , {     0,      0,        0,       8  }    /* ID 012 (--Thermal runaway) */
	   , {     0,      0,        0,       8  }    /* ID 013 (DC_R) */
	   , {     0,      0,        0,       8  }    /* ID 014 (AC_R) */
	   , {     0,      0,        3,       6  }    /* ID 015 (SOC_A) */
	   , {     0,      0,        0,       6  }    /* ID 016 (SOH) */
	   , {     0,      0,        4,       6  }    /* ID 017 (기타> FET OT) */
	   , {     0,      4,        4,       0  }    /* ID 018 (기타> SOC) */
	   , {     0,      0,        0,       0  }    /* ID 019 () */
	   , {     0,      0,        0,       0  }    /* ID 020 () */
};
static uint8_t  g_ErrorLV[20];
#endif

static uint32_t g_100ms_count = 0;

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
static void App_SafetyReaction(E_CTRL_FET _fetCtrl);

static uint8_t CheckOver_S16_DT2RT1(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value);
static uint8_t CheckUnder_S16_DT2RT1(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value);
static uint8_t CheckOver_S16_DT2RT1_Warning(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value);
static uint8_t CheckUnder_S16_DT2RT1_Warning(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value);

static uint8_t CheckOver_S32_DT2RT1(S32CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int32_t _value);
static uint8_t CheckUnder_S32_DT2RT1(S32CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int32_t _value);

static uint8_t CheckOver_U16_DT2RT1(U16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, uint16_t _value);
static uint8_t CheckUnder_U16_DT2RT1(U16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, uint16_t _value);
static uint8_t CheckOver_U16_DT2RT1_Warning(U16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, uint16_t _value);


/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern void App_Diag_init(void)
{
}

/* cf. 테스트 시에만 사용 ??? */
extern void App_DiagClear(void)
{
	PK_MASTERt* pkm = &ga_pkStore.master;

	pkm->Diagnosis.ErrorLevel = 0;
	pkm->Diagnosis.Status1._value = 0;
	pkm->Diagnosis.Status2._value = 0;
	memset(&g_Diag, 0x00, sizeof(g_Diag));
	memset(&g_TimeF2t, 0x00, sizeof(g_TimeF2t));
#if USE_FAULT_LEVEL_TABLE
	memset(g_ErrorLV, 0x00, sizeof(g_ErrorLV));
#endif
}

static void App_SafetyReaction(E_CTRL_FET _fetCtrl)
{
	if(_fetCtrl == E_CTRL_FET_ALL)
	{
		App_FetCntl_PowerOff();
	}
	else if(_fetCtrl == E_CTRL_FET_CHARGE)
	{
		App_FetCntl_PowerChargeOff();
	}
	else if(_fetCtrl == E_CTRL_FET_DISCHARGE)
	{
		App_FetCntl_PowerDischargeOff();
	}

	App_FetCntl_SafetyCheck();
}

extern void App_DiagMain_1000ms(void)
{
}

bool limit_soc_level=1;
extern void App_DiagMain_100ms(void)
{
	uint32_t ii;
	PK_MASTERt*  pkm  = &ga_pkStore.master;
	PK_SETTINGt* pset = &ga_pkStore.flashset.Setting;
	PK_DIAG_ITEM1t* pdig  = &(pkm->Diagnosis.Status1.Error);
	PK_DIAG_ITEM2t* pdig2 = &(pkm->Diagnosis.Status2.Error);

	bool is_CmdClear = pkm->Status.CmdClear;
	pkm->Status.CmdClear = 0;
	g_100ms_count += 1;

/*Limit SOC Check*/
//
//	if( limit_soc_level ) {
//		for (ii = 0; ii < ARRAY_LEN(g_Diag_temp.pack_limit_soc); ++ii)
//			g_Diag_temp.pack_limit_soc[ii]  = CheckUnder_U16_DT2RT1( &(pset->ThF2.pack_UV_H[ii]),  g_TimeF2t.pack_UV_H[ii],  g_100ms_count, g_Diag_temp.pack_limit_soc[ii], pkm->Condition1.SOC );
//
//		if( pdig->pack_UV < EF4_FAULT2 || is_CmdClear)
//			pdig->pack_UV = Uitl_FindMaxU8(g_Diag.pack_UV_H, ARRAY_LEN(g_Diag.pack_UV_H));
//
//	}

	/* (팩 전압) ID 001 ~ 003 */
	if( pset->UseDetection.pack_OV ) {
		for (ii = 0; ii < ARRAY_LEN(g_Diag.pack_OV); ++ii)
			g_Diag.pack_OV[ii]  = CheckOver_U16_DT2RT1( &(pset->ThF2.pack_OV[ii]),  g_TimeF2t.pack_OV[ii],  g_100ms_count, g_Diag.pack_OV[ii], pkm->Pack_V1.CellStack );
//			g_Diag.pack_OV[ii]  = CheckOver_U16_DT2RT1( &(pset->ThF2.pack_OV[ii]),  g_TimeF2t.pack_OV[ii],  g_100ms_count, g_Diag.pack_OV[ii], (pkm->Pack_V2.KL30*10) ); //HIL Test용

		if( pdig->pack_OV < EF4_FAULT2 || is_CmdClear)
			pdig->pack_OV = Uitl_FindMaxU8(g_Diag.pack_OV, ARRAY_LEN(g_Diag.pack_OV));
	}
	if( pset->UseDetection.pack_UV ) {
		if( pkm->Status.IG )
		{
			for (ii = 0; ii < ARRAY_LEN(g_Diag.pack_UV_H); ++ii)
				g_Diag.pack_UV_H[ii]  = CheckUnder_U16_DT2RT1( &(pset->ThF2.pack_UV_H[ii]),  g_TimeF2t.pack_UV_H[ii],  g_100ms_count, g_Diag.pack_UV_H[ii], pkm->Pack_V1.CellStack );
//				g_Diag.pack_UV_H[ii]  = CheckUnder_U16_DT2RT1( &(pset->ThF2.pack_UV_H[ii]),  g_TimeF2t.pack_UV_H[ii],  g_100ms_count, g_Diag.pack_UV_H[ii],  (pkm->Pack_V2.KL30*10) );//HIL Test용
			if( pdig->pack_UV < EF4_FAULT2 || is_CmdClear)
				pdig->pack_UV = Uitl_FindMaxU8(g_Diag.pack_UV_H, ARRAY_LEN(g_Diag.pack_UV_H));
		}
		else
		{
			for (ii = 0; ii < ARRAY_LEN(g_Diag.pack_UV_L); ++ii)
				g_Diag.pack_UV_L[ii]  = CheckUnder_U16_DT2RT1( &(pset->ThF2.pack_UV_L[ii]),  g_TimeF2t.pack_UV_L[ii],  g_100ms_count, g_Diag.pack_UV_L[ii], pkm->Pack_V1.CellStack );
//				g_Diag.pack_UV_L[ii]  = CheckUnder_U16_DT2RT1( &(pset->ThF2.pack_UV_L[ii]),  g_TimeF2t.pack_UV_L[ii],  g_100ms_count, g_Diag.pack_UV_L[ii], (pkm->Pack_V2.KL30*10)  ); //HIL Test용
			if( pdig->pack_UV < EF4_FAULT2 || is_CmdClear)
				pdig->pack_UV = Uitl_FindMaxU8(g_Diag.pack_UV_L, ARRAY_LEN(g_Diag.pack_UV_L));
		}
	}

	/* (셀 전압) ID 004 ~ 006 */
	if( pset->UseDetection.cell_OV ) {
		for (ii = 0; ii < ARRAY_LEN(g_Diag.cell_OV); ++ii)
			g_Diag.cell_OV[ii]  = CheckOver_U16_DT2RT1( &(pset->ThF2.cell_OV[ii]),  g_TimeF2t.cell_OV[ii],  g_100ms_count, g_Diag.cell_OV[ii], pkm->cv_max );
		if( pdig->cell_OV < EF4_FAULT2 || is_CmdClear)
			pdig->cell_OV = Uitl_FindMaxU8(g_Diag.cell_OV, ARRAY_LEN(g_Diag.cell_OV));
	}

	if( pset->UseDetection.cell_UV ) {
		if( pkm->Status.IG )
		{
			for (ii = 0; ii < ARRAY_LEN(g_Diag.cell_UV_H); ++ii)
				g_Diag.cell_UV_H[ii]  = CheckUnder_U16_DT2RT1( &(pset->ThF2.cell_UV_H[ii]),  g_TimeF2t.cell_UV_H[ii],  g_100ms_count, g_Diag.cell_UV_H[ii], pkm->cv_min );
			if( pdig->cell_UV < EF4_FAULT2 || is_CmdClear)
				pdig->cell_UV = Uitl_FindMaxU8(g_Diag.cell_UV_H, ARRAY_LEN(g_Diag.cell_UV_H));
		}
		else
		{
			for (ii = 0; ii < ARRAY_LEN(g_Diag.cell_UV_L); ++ii)
				g_Diag.cell_UV_L[ii]  = CheckUnder_U16_DT2RT1( &(pset->ThF2.cell_UV_L[ii]),  g_TimeF2t.cell_UV_L[ii],  g_100ms_count, g_Diag.cell_UV_L[ii], pkm->cv_min );
			if( pdig->cell_UV < EF4_FAULT2 || is_CmdClear)
				pdig->cell_UV = Uitl_FindMaxU8(g_Diag.cell_UV_L, ARRAY_LEN(g_Diag.cell_UV_L));
		}
	}

	/* (팩 전류) ID 007 ~ 008 */
	if( pset->UseDetection.pack_OC ) {
		for (ii = 0; ii < ARRAY_LEN(g_Diag.pack_OC); ++ii)
			g_Diag.pack_OC[ii]  = CheckOver_S32_DT2RT1( &(pset->ThF2.pack_OC[ii]),  g_TimeF2t.pack_OC[ii],  g_100ms_count, g_Diag.pack_OC[ii], pkm->Current.First );
		if( pdig->pack_OC < EF4_FAULT2 || is_CmdClear)
			pdig->pack_OC = Uitl_FindMaxU8(g_Diag.pack_OC, ARRAY_LEN(g_Diag.pack_OC));
	}
	if( pset->UseDetection.pack_UC ) {
		for (ii = 0; ii < ARRAY_LEN(g_Diag.pack_UC); ++ii)
			g_Diag.pack_UC[ii]  = CheckUnder_S32_DT2RT1( &(pset->ThF2.pack_UC[ii]),  g_TimeF2t.pack_UC[ii],  g_100ms_count, g_Diag.pack_UC[ii], pkm->Current.First );
		if( pdig->pack_UC < EF4_FAULT2 || is_CmdClear)
			pdig->pack_UC = Uitl_FindMaxU8(g_Diag.pack_UC, ARRAY_LEN(g_Diag.pack_UC));
	}
	/* (온도) ID 009 ~ 010 */
	if( pset->UseDetection.pack_OT ) {
		g_Diag.pack_OT = CheckOver_S16_DT2RT1(        &(pset->ThF2.pack_OT), g_TimeF2t.pack_OT, g_100ms_count, g_Diag.pack_OT, pkm->ct_max );
		if( pdig->pack_OT < EF4_FAULT2 || is_CmdClear)
			pdig->pack_OT = g_Diag.pack_OT;
	}
	if( pset->UseDetection.pack_UT ) {
		g_Diag.pack_UT = CheckUnder_S16_DT2RT1(       &(pset->ThF2.pack_UT), g_TimeF2t.pack_UT, g_100ms_count, g_Diag.pack_UT, pkm->ct_min );
		if( pdig->pack_UT < EF4_FAULT2 || is_CmdClear)
			pdig->pack_UT = g_Diag.pack_UT;
	}
	/* (편차) ID 011 ~ 012 */
	if( pset->UseDetection.Imbalance_T ) {
		g_Diag.diff_T  = CheckOver_S16_DT2RT1_Warning(&(pset->ThF2.diff_T),  g_TimeF2t.diff_T,  g_100ms_count, g_Diag.diff_T,  pkm->ct_max - pkm->ct_min);
		pdig->diff_T = g_Diag.diff_T;
	}
	if( pset->UseDetection.Imbalance_V ) {
		if( pkm->Condition1.SOC >= 9500 || pkm->Condition1.SOC <= 500 )  /* 95% 이상 or 5% 이하 */
			g_Diag.diff_V  = CheckOver_U16_DT2RT1_Warning(&(pset->ThF2.diff_Vsoc),  g_TimeF2t.diff_Vsoc,  g_100ms_count, g_Diag.diff_V,  pkm->cv_max - pkm->cv_min);
		else
			g_Diag.diff_V  = CheckOver_U16_DT2RT1_Warning(&(pset->ThF2.diff_V),  g_TimeF2t.diff_V,  g_100ms_count, g_Diag.diff_V,  pkm->cv_max - pkm->cv_min);
		pdig->diff_V = g_Diag.diff_V;
	}

	/* (DCR) ID 013 */
	if( pset->UseDetection.DC_R_Over ) {
		g_Diag.DC_R    = CheckOver_S16_DT2RT1_Warning( &(pset->ThF2.DC_R),   g_TimeF2t.DC_R,  g_100ms_count, g_Diag.DC_R,   pkm->Condition2.DC_R );
		pdig2->DC_R    = g_Diag.DC_R;
	}
	/* (AC Impedance) ID 014 */
	if( pset->UseDetection.AC_R_Over ) {
		g_Diag.AC_R    = CheckOver_S16_DT2RT1_Warning( &(pset->ThF2.AC_R),   g_TimeF2t.AC_R,  g_100ms_count, g_Diag.AC_R,   pkm->Condition2.AC_R );
		pdig2->AC_R    = g_Diag.AC_R;
	}
	/* (SOC Accuracy) ID 015 */
	if( pset->UseDetection.SOC_A_Over ) {
		g_Diag.SOC_A   = CheckOver_S16_DT2RT1_Warning( &(pset->ThF2.SOC_A ), g_TimeF2t.SOC_A, g_100ms_count, g_Diag.SOC_A,  pkm->Condition2.SOC_A  );
		pdig2->SOC_A   = g_Diag.SOC_A;
	}
	/* (Low SOH) ID 016 */
	if( pset->UseDetection.SOH_Under ) {
		g_Diag.SOH     = CheckUnder_S16_DT2RT1_Warning(&(pset->ThF2.SOH),    g_TimeF2t.SOH,   g_100ms_count, g_Diag.SOH,    pkm->Condition1.SOH );
		pdig2->SOH     = g_Diag.SOH;
	}
	/* (FET OT) ID 기타 추가 (017) */
	if( pset->UseDetection.Fet_OT ) {
		g_Diag.fet_OT  = CheckOver_S16_DT2RT1_Warning( &(pset->ThF2.fet_OT),   g_TimeF2t.fet_OT,  g_100ms_count, g_Diag.fet_OT,  pkm->Temper.fet );
		pdig->fet_OT   = g_Diag.fet_OT;
	}
	/* (SOC) ID xxx 기타 추가 (018) */
	if( pset->UseDetection.SOC_Under ) {
		g_Diag.SOC     = CheckUnder_S16_DT2RT1_Warning(&(pset->ThF2.SOC),    g_TimeF2t.SOC,   g_100ms_count, g_Diag.SOC,    pkm->Condition1.SOC );
		pdig2->SOC     = g_Diag.SOC;
	}

	/* ERROR FET 처리 */
	if( pdig->pack_OV >= EF4_FAULT2 || pdig->pack_OC >= EF4_FAULT2 || pdig->cell_OV >= EF4_FAULT2)
	{
		App_SafetyReaction(E_CTRL_FET_CHARGE);
	}
	if( pdig->pack_UV >= EF4_FAULT2 || pdig->pack_UC >= EF4_FAULT2 || pdig->cell_UV >= EF4_FAULT2)
	{
		App_SafetyReaction(E_CTRL_FET_DISCHARGE);
	}
	if( pdig->pack_OT >= EF4_FAULT2 || pdig->pack_UT >= EF4_FAULT2 )
	{
		App_SafetyReaction(E_CTRL_FET_ALL);
	}


//	limit SOC 처리
	if( pdig2->SOC >= EF4_FAULT2)
		{
//			App_SafetyReaction(E_CTRL_FET_ALL);
			updateSystemState(APPLICATION);

		}




	/* ##################################### 기타 포함되지 않은 사항 ##################################### */
	/* (드라이버 IC) ID 011 */
	/* (열 폭주) ID 012 +++++++++++++++++++++ 추후 추가 ???? */

	/* if there are some fet error happen. */
	/*
	if ((pdig->fet0 == 0) && (pdig->fet1 == 0)) {
		int8_t val = App_Fet_Diag();
		pdig->fet0 = (val >> 0) & 0x01;
		pdig->fet1 = (val >> 1) & 0x01;
	}
    */

#if USE_FAULT_LEVEL_TABLE
	uint8_t err_level, id=0;

	/* ERROR Level 처리 */
	g_ErrorLV[id] = gtb_ERROR[id][pdig->pack_OV]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->pack_UV]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->cell_OV]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->cell_UV]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->pack_OC]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->pack_UC]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->pack_OT]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->pack_UT]; id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->diff_T];  id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->diff_V];  id++;
	g_ErrorLV[id] = gtb_ERROR[id][EF4_NORMAL];    id++;
	g_ErrorLV[id] = gtb_ERROR[id][EF4_NORMAL];    id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig2->DC_R];   id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig2->AC_R];   id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig2->SOC_A];  id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig2->SOH];    id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig->fet_OT];  id++;
	g_ErrorLV[id] = gtb_ERROR[id][pdig2->SOC];    id++;
	err_level = Uitl_FindMaxU8(g_ErrorLV, id);

	if( err_level >= pkm->Diagnosis.ErrorLevel)
		pkm->Diagnosis.ErrorLevel = err_level;
	else
	{
		/* 에러레벨이 작아지는 경우 2,5,6,7,8은 자동 복구 되지 않고 Power을 껐다 켜야 복구 된다. */
		if( pkm->Diagnosis.ErrorLevel == 2 || pkm->Diagnosis.ErrorLevel >= 5 )
		{
			;
		}
		else
		{   /* 자동 복구 */
			pkm->Diagnosis.ErrorLevel = err_level;
		}
	}
	switch(pkm->Diagnosis.ErrorLevel)
	{
	case 0:    /* No Fault */
		break;
	case 1:    /* Tiny Fault */
		break;
	case 2:    /* Forbid Close */
		break;
	case 3:    /* Performance Limited 1 (100%, 100% ) */
		break;
	case 4:    /* Performance Limited 2 ( 50%,  50% ) */
		break;
	case 5:    /* Performance Limited 3 ( 10%, 100W ) */
		break;
	case 6:    /* Delay Open 1 (10.0 s) */
	case 7:    /* Delay Open 2 (0.2 s)  */
	case 8:    /* Immediately Open */
		/* ID 007 ~ ID 018 */
//		if( Uitl_FindMaxU8(&(g_ErrorLV[6]), 12) >= 6)   /* 12개 DTC */
//			App_SafetyReaction(E_CTRL_FET_ALL);
//		else
//		{
//			/* pOV_0, cOV_2, pOC_4 */
//			if( g_ErrorLV[0] >= 6 || g_ErrorLV[2] >= 6 || g_ErrorLV[4] >= 6 ) {
//				App_SafetyReaction(E_CTRL_FET_CHARGE);
//			}
//			/* pUV_1, cUV_3, pUC_5 */
//			else {
//				App_SafetyReaction(E_CTRL_FET_DISCHARGE);
//			}
//		}
//		break;
//	}
#endif
}


static uint8_t CheckOver_S16_DT2RT1(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value)
{
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.fault1, 1.fault2, clear> 2.fault1, 3.fault2 */
	/* ## detection time */
	if( _value >= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value >= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT2;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_FAULT1;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT2 )
		{
			if( _value < _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_FAULT1 && _pre_status < EF4_FAULT2 )
		{
			if(_value < _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}
static uint8_t CheckUnder_S16_DT2RT1(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value)
{
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.fault1, 1.fault2, clear> 2.fault1, 3.fault2 */
	/* ## detection time */
	if( _value <= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value <= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT2;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_FAULT1;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT2 )
		{
			if( _value > _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_FAULT1 && _pre_status < EF4_FAULT2 )
		{
			if(_value > _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}
static uint8_t CheckOver_S16_DT2RT1_Warning(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value)
{
	/* 구조체 변수는 fault1, fault2를 재활용 한다. */
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.warning, 1.fault1, clear> 2.warning, 3.fault1 */
	/* ## detection time */
	if( _value >= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value >= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT1;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_WARNING;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT1 )
		{
			if( _value < _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_WARNING && _pre_status < EF4_FAULT1 )
		{
			if(_value < _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}
static uint8_t CheckUnder_S16_DT2RT1_Warning(S16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int16_t _value)
{
	/* 구조체 변수는 fault1, fault2를 재활용 한다. */
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.warning, 1.fault1, clear> 2.warning, 3.fault1 */
	/* ## detection time */
	if( _value <= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value <= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT1;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_WARNING;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT1 )
		{
			if( _value > _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_WARNING && _pre_status < EF4_FAULT1 )
		{
			if(_value > _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}

static uint8_t CheckOver_S32_DT2RT1(S32CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int32_t _value)
{
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.fault1, 1.fault2, clear> 2.fault1, 3.fault2 */
	/* ## detection time */
	if( _value >= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value >= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT2;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_FAULT1;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT2 )
		{
			if( _value < _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_FAULT1 && _pre_status < EF4_FAULT2 )
		{
			if(_value < _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) {
			_ms100[3] = 0;
			return status;
		}
		if( _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) {
			_ms100[2] = 0;
			return status;
		}
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}
static uint8_t CheckUnder_S32_DT2RT1(S32CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, int32_t _value)
{
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.fault1, 1.fault2, clear> 2.fault1, 3.fault2 */
	/* ## detection time */
	if( _value <= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value <= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT2;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_FAULT1;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT2 )
		{
			if( _value > _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_FAULT1 && _pre_status < EF4_FAULT2 )
		{
			if(_value > _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}

static uint8_t CheckOver_U16_DT2RT1(U16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, uint16_t _value)
{
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.fault1, 1.fault2, clear> 2.fault1, 3.fault2 */
	/* ## detection time */
	if( _value >= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value >= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT2;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_FAULT1;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT2 )
		{
			if( _value < _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_FAULT1 && _pre_status < EF4_FAULT2 )
		{
			if(_value < _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}
static uint8_t CheckUnder_U16_DT2RT1(U16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, uint16_t _value)
{
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.fault1, 1.fault2, clear> 2.fault1, 3.fault2 */
	/* ## detection time */
	if( _value <= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value <= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT2;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_FAULT1;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT2 )
		{
			if( _value > _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_FAULT1 && _pre_status < EF4_FAULT2 )
		{
			if(_value > _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}
static uint8_t CheckOver_U16_DT2RT1_Warning(U16CONTH_2t* _pth, uint32_t _ms100[], uint32_t _ms100tick, uint8_t _pre_status, uint16_t _value)
{
	/* 구조체 변수는 fault1, fault2를 재활용 한다. */
	uint8_t  status;
	uint32_t ms_clear = _pth->release.ms100;

	/* --detec> 0.warning, 1.fault1, clear> 2.warning, 3.fault1 */
	/* ## detection time */
	if( _value >= _pth->detection.fault1 ) { if( _ms100[0] == 0 ) _ms100[0] = _ms100tick; }
	else                                     _ms100[0] = 0;
	/* # */
	if( _value >= _pth->detection.fault2 )  { if( _ms100[1] == 0 ) _ms100[1] = _ms100tick; }
	else                                      _ms100[1] = 0;

	/* # detection 상태 구함 */
	if(      _ms100[1] > 0 && _ms100tick - _ms100[1] >= _pth->detection.ms100_f2) status = EF4_FAULT1;
	else if( _ms100[0] > 0 && _ms100tick - _ms100[0] >= _pth->detection.ms100_f1) status = EF4_WARNING;
	else                                                                          status = EF4_NORMAL;

	/* #### 더 높은 에러 발생 > return 및 해제 timer clear */
	if( status > _pre_status )
	{
		_ms100[2] = _ms100[3] = 0;
		return status;
	}

	/* #### NORMAL이 아니면 해제 설정 검사 */
	if( _pre_status != EF4_NORMAL )
	{
		/* ## release time */
		if( _pre_status >= EF4_FAULT1 )
		{
			if( _value < _pth->release.fault2 ) { if( _ms100[3] == 0 ) _ms100[3] = _ms100tick; }
			else                                _ms100[3] = 0;
		}
		else if( _pre_status >= EF4_WARNING && _pre_status < EF4_FAULT1 )
		{
			if(_value < _pth->release.fault1 )  { if( _ms100[2] == 0 ) _ms100[2] = _ms100tick; }
			else                                _ms100[2] = 0;
		}

		/* # release 상태 구함 */
		if(      _ms100[2] > 0 && _ms100tick - _ms100[2] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
		else if( _ms100[3] > 0 && _ms100tick - _ms100[3] >= ms_clear) { _ms100[2] = _ms100[3] = 0; return status; }
	}

	/* #### 걸리는 것 없으면 기존 값 return */
	return _pre_status;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#if PRINT_MANAGER
#endif
