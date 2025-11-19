/*
 * App_SOH.h
 *
 *  Created on: 2023. 9. 12.
 *      Author: USER
 */
#pragma once
#include "../_global.h"


#define MAX_DATA_ENTRIES 20

/*  Define the structure (with padding added to maintain an 8-byte size) */
struct BatterySohInfo {
    float battery_soh;
/*
    uint16_t battery_soc_min;
    uint16_t battery_soc_max;
    float battery_soh[5];
    float battery_soh_avg;
	uint8_t soh_memory_status;
    uint8_t dummy[4];
*/
};

/*  Structure to represent data entry */
struct SOHEntry {
    float soh;
    /*  Add more fields as needed */
};

/*  Structure to represent SOH data storage */
struct SOHStorage {
    struct SOHEntry entries[MAX_DATA_ENTRIES];
    int count;
};

void App_SOH_Est_Init(void);
void App_SOH_Est(void);
void updateSOH(void);
void WriteSOH(float WriteSOC);
void EisSoh_Read(void);
void add_soh_entry(struct SOHStorage *storage, float soh);

extern struct BatterySohInfo batterySohInfo;
/* extern struct BatterySohInfo batteryInfo_temp; */

extern void AppSOH_Update(void);
extern void AppSOH_SetStart(float _init_soh);
extern float AppSOH_GetStart(void);
extern void AppSOH_ResetSave(float _soh);

