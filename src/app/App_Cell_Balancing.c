/*
 * App_Cell_Balancing.c
 *
 *  Created on: 2023. 8. 14.
 *      Author: USER
 */


#include "App_Cell_Balancing.h"

#include "../sensor/MC33772C/bcc/bcc.h"
#include "../sensor/MC33772C/common.h"
#include "../sensor/MC33772C/bcc/bcc_communication.h"

#define CELL_MSR_BASED_NUM 19u
#define ONE_MIN_CELLBALANCING 1
#define TWO_MIN_CELLBALANCING 2

bcc_status_t status=0;
int BalSwitchSts=0;

void App_Cell_Balancing(int CellBalData, uint8_t CelBal_Timer0, uint8_t CelBal_Timer1, uint8_t CelBal_Timer2, uint8_t CelBal_Timer3)
{
	bcc_status_t bccError;

	uint16_t readVal;

	if(CellBalData&0x01)
	{
		bccError = BCC_CB_Enable(&g_bccData.drvConfig, BCC_CID_DEV1, true);
	}
	else if(~(CellBalData&0x01))
	{
		bccError = BCC_CB_Enable(&g_bccData.drvConfig, BCC_CID_DEV1, false);
	};

	if(CellBalData&0x02)
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT1, true, CelBal_Timer0);
	}
	else if(~(CellBalData&0x02))
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT1, false, CelBal_Timer0);
	}

	if(CellBalData&0x04)
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT2, true, CelBal_Timer1);
	}
	else if(~(CellBalData&0x04))
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT2, false, CelBal_Timer1);
	}

	if(CellBalData&0x08)
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT5, true, CelBal_Timer2);
	}
	else if(~(CellBalData&0x08))
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT5, false, CelBal_Timer2);
	}

	if(CellBalData&0x10)
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT6, true, CelBal_Timer3);
	}
	else if(~(CellBalData&0x10))
	{
		bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1, CELL_MSR_BASED_NUM - BCC_MSR_CELL_VOLT6, false, CelBal_Timer3);
	}

	else
	{
		NULL;
	};
	status = BCC_Reg_Read(&g_bccData.drvConfig, BCC_CID_DEV1, MC33771C_CB_DRV_STS_OFFSET, 1U, &readVal);
	BalSwitchSts = readVal;

	/*
		bcc_status_t BCC_CB_SetIndividual(bcc_drv_config_t* const drvConfig,
		    const bcc_cid_t cid, const uint8_t cellIndex, const bool enable,
		    const uint16_t timer)
*/

}

extern uint16_t App_Cell_BalancingSts()
{
	uint16_t CellBalSts;
	BCC_Reg_Read(&g_bccData.drvConfig, BCC_CID_DEV1, MC33771C_CB_DRV_STS_OFFSET, 1U, &CellBalSts);
	return CellBalSts;
}
