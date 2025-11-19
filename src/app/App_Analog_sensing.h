/*
 * App_Analog_sensing.h
 *
 *  Created on: 2023. 8. 7.
 *      Author: USER
 */
#pragma once
#include "../_global.h"

#include "../board/Adc.h"
#include "Adc_Sar_Ip.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "App_FetCntl.h"

void App_AnalogSensing(void);
void App_2410CrrentSensing_measurement(void);
void App_KL30_measurement(void);
float App_CurrentSensor2410(void);

uint16_t App_KL30_read(void);
uint16_t App_KL30B_read(void);
