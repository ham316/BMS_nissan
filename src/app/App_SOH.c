/*
 * App_SOH.c
 *
 *  Created on: 2023. 9. 12.
 *      Author: USER
 */
#include "App_SOH.h"

#include "App_FetCntl.h"
#include "App_sensor_batt.h"
#include "App_SOC.h"
#include "FlashBms.h"

#define SOH_MEMORY_NOT_INIIALIZED 	0xFF
#define SOH_MEMORY_INIIALIZED 		0x80
#define SOH_MEMORY_AVG_CAL_READY 	0x40
#define SOH_MEMORY_CAL_IN_PROGRESS 	0x20

#define MEMORY_

#define CHARGING_CHECK_CURR_VALUE -50/* Charging 50A */
#define CHARGING_CHECK_SEC_CONDITION 50/* SEC */

#define CHARGING_FINISHED 2
#define CHARGING_ON 1
#define CHARGING_OFF 0

struct SOHEntry SohEntry;
struct BatteryInfo batteryInfo_temp_AppSoh;

struct BatteryInfo batteryInfo_Soh_Temp;
struct BatteryInfo batteryInfo_temp_Soh_Temp;

struct BatteryCap batteryCap;

/*  Create an SOH storage */
struct SOHStorage my_soh_storage = {0}; /*  Initialize count to 0 */

bool bSOHInit=1;
uint32_t ChargingConditionCheck = 0;
uint8_t Measure_Soh_cap_condition = 0;


/*  Function to find the minimum value */
float findMin(float arr[], int n) {
    float min = arr[0];

    /*  Iterate through the array to find the minimum value */
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    return min;
}

/*  Function to find the maximum value */
float findMax(float arr[], int n) {
    float max = arr[0];

    /*  Iterate through the array to find the maximum value */
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    return max;
}

/*  Function to add a new SOH entry to the storage */
void add_soh_entry(struct SOHStorage *storage, float soh) {
    /*  If the storage is full, overwrite the oldest entry */
    if (storage->count >= MAX_DATA_ENTRIES) {
        /*  Shift all entries to the left to make room for the new entry */
        for (int i = 0; i < MAX_DATA_ENTRIES - 1; i++) {
            memcpy(&storage->entries[i], &storage->entries[i + 1], sizeof(struct SOHEntry));
        }
        /*  Decrement count to stay within the limit */
        storage->count--;
    }

    /*  Add the new entry at the end */
    storage->entries[storage->count].soh = soh;

    /*  Increment count */
    storage->count++;
}

void App_SOH_Est_Init(void)
{
	if(bSOHInit)
	{
		/* xxxx readBatteryInfo(&batteryInfo); */
		if(batteryInfo.soh_memory_status==SOH_MEMORY_NOT_INIIALIZED)/* If not initialized, initialize */
		{
			batteryInfo.soh_memory_status = 0x00;/* initialize soh memory */
			for(int i=0; i < BATTERY_SOH_BUFFER_MAX; i++)
			{
				batteryInfo.battery_soh[i] = 1.0;
			}
			batteryInfo.battery_soh_avg = 1.0;/* SOH init point, Set soh value to 100% */
			batteryInfo.soh_cal_position = 0;
			batteryInfo.soh_memory_status = SOH_MEMORY_CAL_IN_PROGRESS;
		}
		else if(batteryInfo.soh_memory_status == SOH_MEMORY_AVG_CAL_READY)
		{
			if(batteryInfo.soh_cal_position ==  0x00)
			{
				batteryInfo.soh_memory_status = SOH_MEMORY_CAL_IN_PROGRESS;

				batteryInfo.battery_soh_avg
				= ((batteryInfo.battery_soh[0]+batteryInfo.battery_soh[1]+batteryInfo.battery_soh[2]
				+batteryInfo.battery_soh[3]+batteryInfo.battery_soh[4])-findMin(batteryInfo.battery_soh,BATTERY_SOH_BUFFER_MAX)-findMax(batteryInfo.battery_soh,BATTERY_SOH_BUFFER_MAX))/3;

			}
			else
			{

			}
		}
		else if(batteryInfo.soh_memory_status == SOH_MEMORY_CAL_IN_PROGRESS)
		{
			NULL;
		};
        /* step1. Read data from flash memory */
		/* xxxx writeBatteryInfo(&batteryInfo); */

		bSOHInit=0;
	}

}
void App_SOH_Est(void)
{
	PK_MASTERt* pkm = &ga_pkStore.master;

	float diffSocCahrge=0;
/* 	add_soh_entry(&my_soh_storage, 95.5); */
	if((ReadSOC()<0.5f)&&(pkm->Current.First < CHARGING_CHECK_CURR_VALUE)&&(Measure_Soh_cap_condition == CHARGING_OFF))/* Start charging */
	{
		ChargingConditionCheck++;/* init checking charging state for 50sec */
		if(ChargingConditionCheck>CHARGING_CHECK_SEC_CONDITION)
		{
			Measure_Soh_cap_condition = CHARGING_ON;
			batteryCap.StartChargeCap = App_Capacity_Charge();
			batteryCap.StartSOC = ReadSOC();
			ChargingConditionCheck=0;
		}
	}

	else if(pkm->Current.First >= CHARGING_CHECK_CURR_VALUE)/* Release charging condition */
	{
		Measure_Soh_cap_condition = CHARGING_OFF;
		ChargingConditionCheck = 0;/* counter reset */
	}

	else if(Measure_Soh_cap_condition == CHARGING_ON)
	{
		if(batteryInfo.battery_soc == 1)/* Charge battery fully. */
		{
			Measure_Soh_cap_condition = CHARGING_FINISHED;
			batteryCap.EndChargeCap = App_Capacity_Charge();
			batteryCap.EndSOC = ReadSOC();
			diffSocCahrge = batteryCap.EndSOC - batteryCap.StartSOC;
			if(diffSocCahrge==0)
			{
				diffSocCahrge = 0.0001f;
			}

			batteryInfo.battery_soh[batteryInfo.soh_cal_position] = ((batteryCap.StartChargeCap - batteryCap.EndChargeCap)/(diffSocCahrge))/BATT_CAPACITY;
			batteryInfo.soh_cal_position++;
			if(batteryInfo.soh_cal_position == BATTERY_SOH_BUFFER_MAX)
			{
				batteryInfo.soh_cal_position = 0;/* Set the memory buffer position to zero */
				batteryInfo.soh_memory_status = SOH_MEMORY_AVG_CAL_READY;
			}
			else
			{
				batteryInfo.soh_memory_status=SOH_MEMORY_CAL_IN_PROGRESS;
			};
			/* xxxx writeBatteryInfo(&batteryInfo); */
		}
	}
}

void EisSoh_Read(void)
{

}
void updateSOH(void)
{

}
void WriteSOH(float WriteSOC)
{

}



static float g_soh_start = 0.0f;

extern void AppSOH_Update(void)
{
	PK_MASTERt*  pkm  = &ga_pkStore.master;
	PK_SETTINGt* pset = &ga_pkStore.flashset.Setting;

	float soh, soh_add;

	soh_add = 0.0f;
	soh = g_soh_start + soh_add;

	/* cf> offset 변경은 판단 및 상단 올릴때만 적용되게 한다. SOC 계산에는 영향 없게함. */
	pkm->Condition1.SOH = (soh * 100.0f);   /* x 0.01 scale */
	pkm->Condition1.SOH += (ga_pkStore.flashset.PackOffset[EPACK_SOH][0] * 0.01f);

	gp_FlashBms->soh = soh;
}
extern void AppSOH_SetStart(float _init_soh)
{
	g_soh_start = _init_soh;
}
extern float AppSOH_GetStart(void)
{
	return g_soh_start;
}
extern void AppSOH_ResetSave(float _soh)
{
	g_soh_start   = _soh;

	/* cf> total_xxx 는 분리해서 clear할 필요성 있음 */
	gp_FlashBms->soh = _soh;
	FlashBms_Save();
}

