/*
 * App_SOC.h
 *
 *  Created on: 2023. 8. 29.
 *      Author: USER
 */
#pragma once
#include "../_global.h"

#include "App_sensor_batt.h"

#define LOW_CURRENT_TIMER 0x01
#define SOC_CAL_FACTOR 100000
#define SOC_INTERPOL_CAL_FACTOR 100


#define BATT_CAPACITY 20.0f/* 20Ah */
#define TIME_VAR_HOUR 3600
#define TIME_VAR_mSEC 10/* 10msec */
#define TIME_VAR_SEC 1/* 1sec */


#define BATTERY_SOH_BUFFER_MAX 5
/*  Define the structure (with padding added to maintain an 8-byte size) */
struct BatteryInfo {
    float battery_soc;
    uint16_t battery_soc_min;
    uint16_t battery_soc_max;
    float battery_soh[BATTERY_SOH_BUFFER_MAX];
    float battery_soh_avg;
	uint8_t soh_memory_status;
	uint8_t soh_cal_position;
	float Charge_cap;
	float Discharge_cap;
    uint8_t dummy[4];
};
struct BatteryCap {
	float StartChargeCap;
	float EndChargeCap;
	float StartSOC;
	float EndSOC;
};

void App_SOC_Est_Init(void);
void App_SOC_Est(void);
void updateSOC(void);
float App_Capacity_Charge(void);
float App_Capacity_Discharge(void);

void WriteSOC(float WriteSOC);
float ReadSOC(void);

extern struct BatteryInfo batteryInfo;
extern struct BatteryInfo batteryInfo_temp;

extern void Sys_sec_start_timer(void);

extern uint32_t Sys_sec_stop_timer(void);

extern void Sys_sec_pause_timer(void);

extern void AppSOC_Update(void);
extern void AppSOC_SetStart(float _init_soc);
extern void AppSOC_ResetSave(float _soc);
extern void AppSOC_OnlyResetSave(float _soc);
