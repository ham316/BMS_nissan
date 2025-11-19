/*
 * App_FetCntl.h
 *
 *  Created on: 2023. 8. 2.
 *      Author: USER
 */
#pragma once
#include "../_global.h"


void App_FetCntl_PowerOn(void);
void App_FetCntl_PowerOff(void);

uint16 App_Fet_Diag(void);

void App_FetCntl_SafetyCheck(void);
void App_FetCntl_PowerChargeOn(void);
void App_FetCntl_PowerChargeOff(void);
void App_FetCntl_PowerDischargeOn(void);
void App_FetCntl_PowerDischargeOff(void);
void App_FetCntl_Set_edge(void);

uint16 App_Fet_Diag_read(void);
uint16 App_Fet_status(void);

void App_FetCntl_Deinit(void);


