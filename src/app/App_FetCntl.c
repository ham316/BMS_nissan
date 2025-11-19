/*
 * App_FetCntl.c
 *
 *  Created on: 2023. 8. 2.
 *      Author: USER
 */
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "App_FetCntl.h"

#define FET_ON 1
#define FET_OFF 0
// FET EN 제어 테스트용
/*
#define EIS_STOP_RXBMS_PIN      10u
#define EIS_STOP_RXBMS_PORT     PTD_H_HALF
;
*/
//#define FET_OPERATION_ON Siul2_Dio_Ip_WritePin(EIS_STOP_RXBMS_PORT, EIS_STOP_RXBMS_PIN, FET_ON);
//#define FET_OPERATION_OFF Siul2_Dio_Ip_WritePin(EIS_STOP_RXBMS_PORT, EIS_STOP_RXBMS_PIN, FET_OFF);

#define FET_OPERATION_ON Siul2_Dio_Ip_WritePin(EN_2ED2410_PORT, EN_2ED2410_PIN, FET_ON);
#define FET_OPERATION_OFF Siul2_Dio_Ip_WritePin(EN_2ED2410_PORT, EN_2ED2410_PIN, FET_OFF);

/*
 * Charge FET Control on = High, off = Low
 */
#define FET_DISCHARGE_DIRECTION_ON Siul2_Dio_Ip_WritePin(D_FET_STATUS_PORT, D_FET_STATUS_PIN, FET_OFF);
#define FET_DISCHARGE_DIRECTION_OFF Siul2_Dio_Ip_WritePin(D_FET_STATUS_PORT, D_FET_STATUS_PIN, FET_ON);
#define FET_DISCHARGE_SET_ON Siul2_Dio_Ip_WritePin(D_FET_SET_PORT, D_FET_SET_PIN, FET_ON);
#define FET_DISCHARGE_SET_OFF Siul2_Dio_Ip_WritePin(D_FET_SET_PORT, D_FET_SET_PIN, FET_OFF);
/*
 * Discharge FET Control on = Low, off = High
 */
#define FET_CHARGE_DIRECTION_ON Siul2_Dio_Ip_WritePin(C_FET_STATUS_PORT, C_FET_STATUS_PIN, FET_ON);
#define FET_CHARGE_DIRECTION_OFF Siul2_Dio_Ip_WritePin(C_FET_STATUS_PORT, C_FET_STATUS_PIN, FET_OFF);
#define FET_CHARGE_SET_ON Siul2_Dio_Ip_WritePin(C_FET_SET_PORT, C_FET_SET_PIN, FET_ON);
#define FET_CHARGE_SET_OFF Siul2_Dio_Ip_WritePin(C_FET_SET_PORT, C_FET_SET_PIN, FET_OFF);

#define SAFETY_STATE 0
#define NORMAL_STATE 1

/* #define INT_2ED2410_STATE Siul2_Dio_Ip_ReadPin(INT_2ED2410_PORT, INT_2ED2410_PIN, FET_ON); */




/* INA_2ED2410_PIN Discharge */
/* INB_2ED2410_PIN Charge */

uint8 FetCntlState=0;
uint8 safety_state=0, DG1=0, DG2=0;
uint16 Fet_Diag=0;

uint16 App_Fet_Diag(void)
{
	uint16 Fet_Diag_LV=0;
	/* safety_state = Siul2_Dio_Ip_ReadPin(INT_2ED2410_PORT, INT_2ED2410_PIN); */
	/* if(safety_state==SAFETY_STATE)//Safety mode */
	if(Siul2_Dio_Ip_ReadPin(INT_2ED2410_PORT, INT_2ED2410_PIN))/* Safety mode checking */
	{
		DG1 = Siul2_Dio_Ip_ReadPin(DG1_2ED2410_PORT, DG1_2ED2410_PIN);
		/* DG0 is logic high if SAFESTATE because of CP or UVLO */
		/* DG0 is logic low if SAFESTATE because of SC or VS(UV) */

		DG2 = Siul2_Dio_Ip_ReadPin(DG2_2ED2410_PORT, DG2_2ED2410_PIN);
		/* DG1 is logic high if SAFESTATE because of CP or SC or VS(UV) */
		/* DG1 is logic low if SAFESTATE because of UVLO */

		Fet_Diag_LV = (DG1<<1)|DG2;
	}
	else
	{
		Fet_Diag_LV = 0;
	}

	Fet_Diag = Fet_Diag_LV;
	return Fet_Diag_LV;
}

void App_FetCntl_SafetyCheck(void)
{
	safety_state = Siul2_Dio_Ip_ReadPin(INT_2ED2410_PORT, INT_2ED2410_PIN);
	DG1 = Siul2_Dio_Ip_ReadPin(DG1_2ED2410_PORT, DG1_2ED2410_PIN);
	DG2 = Siul2_Dio_Ip_ReadPin(DG2_2ED2410_PORT, DG2_2ED2410_PIN);

	if(safety_state == SAFETY_STATE)
	{
//		FET_OPERATION_OFF
	}
}

void App_FetCntl_Set_edge(void){

//	Operation Edge  - Charge
	FET_CHARGE_SET_ON
	Delay_ms(1);
	FET_CHARGE_SET_OFF
	Delay_ms(1);
	FET_CHARGE_SET_ON
	Delay_ms(1);
	FET_CHARGE_SET_OFF
	Delay_ms(1);
//	Operation Edge  - Charge
	FET_DISCHARGE_SET_ON
	Delay_ms(1);
	FET_DISCHARGE_SET_OFF
	Delay_ms(1);
	FET_DISCHARGE_SET_ON
	Delay_ms(1);
	FET_DISCHARGE_SET_OFF
	Delay_ms(1);

}

void App_FetCntl_PowerOn(void)
{
	FET_OPERATION_ON
//FET Switch
//	FET_DISCHARGE_DIRECTION_ON
//	FET_CHARGE_DIRECTION_ON

//	App_FetCntl_Set_edge();

	FetCntlState=0;
}

void App_FetCntl_PowerOff(void)
{

	FET_OPERATION_OFF
//	FET_DISCHARGE_DIRECTION_OFF
//	FET_CHARGE_DIRECTION_OFF

//	App_FetCntl_Set_edge();

	FetCntlState=1;

}

void App_FetCntl_PowerChargeOn(void)
{
//	FET_OPERATION_ON
	FET_CHARGE_DIRECTION_ON

	App_FetCntl_Set_edge();

	FetCntlState=0;
}

void App_FetCntl_PowerChargeOff(void)
{
//	FET_OPERATION_ON
	FET_CHARGE_DIRECTION_OFF

	App_FetCntl_Set_edge();

	FetCntlState=1;
}

void App_FetCntl_PowerDischargeOn(void)
{
//	FET_OPERATION_ON
	FET_DISCHARGE_DIRECTION_ON

	App_FetCntl_Set_edge();

	FetCntlState=0;
}

void App_FetCntl_PowerDischargeOff(void)
{
//	FET_OPERATION_ON
	FET_DISCHARGE_DIRECTION_OFF

	App_FetCntl_Set_edge();

	FetCntlState=1;
}

uint16 App_Fet_Diag_read(void)
{
	uint16 temp=0;
	temp = Fet_Diag;

	return temp;
}

uint16 App_Fet_status(void)
{
	uint16 temp=0;
	temp = FetCntlState;

	return temp;
}

void App_FetCntl_Deinit(void)
{
	FET_OPERATION_OFF
}
