#include "App_SOC.h"

#include <stdio.h>
#include <math.h>

#include "App_FetCntl.h"
#include "App_sensor_batt.h"
#include "FlashBms.h"
#include "App_SOH.h"

#define SIZE_ABLE_WRITE_SOC 48/* 16 */
#define SOC_MAX 1
#define SOC_MIN 0

/*  Collect data points representing the relationship between OCV and SOC, */
/*  or use data provided by the battery manufacturer. For example, the following data is */
/*  hypothetical data for a simple example. */
float ocv_data[][21] = {
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at -20��C (e.g., volts) */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at -10��C */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at 0��C */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at 10��C */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at 20��C */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at 30��C */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at 40��C */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}, /*  OCV values at 50��C */
    {2.6729, 2.9381, 3.2032, 3.2184, 3.2336, 3.2503, 3.2671, 3.281, 3.295, 3.2957, 3.2964, 3.2978, 3.2992, 3.3092, 3.3192, 3.3283, 3.3375, 3.3383, 3.339, 3.4404, 3.5417}  /*  OCV values at 60��C */
};
float soc_data[] = {0.0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5, 0.55, 0.6, 0.65, 0.7, 0.75, 0.8, 0.85, 0.9, 0.95, 1.0}; /*  SOC values (0 to 1) */

/*  Define an array to store temperature coefficients for current adjustment */
/*  These coefficients correspond to temperature values in Celsius */
double temperatureCoefficients[] = {
	1.0, /*  -20��C */
	1.0, /*  -10��C */
	1.0, /*  0��C */
	1.0, /*  10��C */
	1.0, /*  20��C */
	1.0, /*  30��C */
	1.0  /*  40��C */
};
double capacityCoefficients[] = {
	1.0, /*  -20��C */
	1.0, /*  -10��C */
	1.0, /*  0��C */
	1.0, /*  10��C */
	1.0, /*  20��C */
	1.0, /*  30��C */
	1.0  /*  40��C */
};
static bool WFlashFlag=0;
static float ChargeCap=0, DischargeCap=0;
static uint8_t bTimerConditionFlag=0;
bool bSOCInit=1;
static int Low_current_condition=0;
static uint32_t Low_Curr_timer=0;
struct BatteryInfo batteryInfo;
struct BatteryInfo batteryInfo_temp;

/*  Use linear interpolation to model the relationship between OCV and SOC based on temperature. */
float interpolate_soc(float ocv, float ocv_data[], float soc_data[], int data_length,float temperature) {
    if (ocv <= ocv_data[0]) {
        return soc_data[0];
    }
    else if (ocv >= ocv_data[data_length - 1]) {
        /* float temp = ocv_data[data_length - 1]; */
        return soc_data[data_length - 1];
    }
    else {
        /*  Linear interpolation between OCV and SOC */
        int i;
        for (i = 1; i < data_length; i++) {
            if (ocv <= ocv_data[i]) {
                float soc1 = soc_data[i - 1];
                float soc2 = soc_data[i];
                float ocv1 = ocv_data[i - 1];
                float ocv2 = ocv_data[i];
                return soc1 + (soc2 - soc1) * (ocv - ocv1) / (ocv2 - ocv1);
            }
        }
    }
    return -1.0; /*  Error handling */
}
void App_SOC_Est_Init(void){
	PK_MASTERt* pkm = &ga_pkStore.master;

	float current_ocv = (float)App_max_CellV_read()/1000000;/* , max_current_ocv = 3.5, min_current_ocv = 3.5; // Current OCV of the battery (e.g., volts) */
	float temperature = pkm->Cell_T.t0 * 0.01; /*  Battery temperature (e.g., -4.5 degrees Celsius) */
/* 	float temperature = App_Temperature_read_33771_2()/100; // Battery temperature (e.g., -4.5 degrees Celsius) */


    int data_length = sizeof(ocv_data[0]) / sizeof(ocv_data[0][0]);
    float fOcvSOC = 0;

    if(bSOCInit == 1)
    {
        /* step1. Read data from flash memory */
    	/* xxxx readBatteryInfo(&batteryInfo); */
    	batteryInfo_temp = batteryInfo;

    	/* No soc data in rom */
    	if((batteryInfo.battery_soc>=0)||(batteryInfo.battery_soc<=1))/* 0xff ff ff ff */
    	{
    		/* WFlashFlag=1; */
    	}
    	else if((batteryInfo.battery_soc<0)||(batteryInfo.battery_soc>1))/* 0xff ff ff ff */
    	{
    		/* batteryInfo.battery_soc = batteryInfo.battery_soc_min = batteryInfo.battery_soc_max = 50*SOC_CAL_FACTOR;//50% */
    		batteryInfo.battery_soc = 0.5;/* 50% */
    		WFlashFlag=1;
    	}
    	else if(batteryInfo.battery_soc>1)/* 100% */
    	{
    		batteryInfo.battery_soc = 1;/* 100% */
    		WFlashFlag=1;
    	}
    	else
    	{
    		/* batteryInfo.battery_soc = batteryInfo.battery_soc_min = batteryInfo.battery_soc_max = 50*SOC_CAL_FACTOR;//50% */
    		batteryInfo.battery_soc = 0.5;/* 50% */
    		WFlashFlag=1;
    	}


    	/* step2. OCV SOC checking */
		/*  Adjust the index to start from -20 degrees */
    	/*  Interpolate soc range 1.0~0 */
		fOcvSOC = interpolate_soc(current_ocv, ocv_data[(int)((temperature + 20) / 10)], soc_data, data_length, temperature);

		if((fOcvSOC>0.95f)&&(batteryInfo.battery_soc<0.95f))
		{
			batteryInfo.battery_soc = fOcvSOC;
			WFlashFlag=1;
		}
    	else
    	{
    		NULL;
    	}

        bSOCInit=0;
    };
}

void App_SOC_Est(void){
	PK_MASTERt* pkm = &ga_pkStore.master;

	/*  Measure the current OCV of the battery and find the SOC. */
	float current_ocv = (float)App_max_CellV_read()/1000000;/* , max_current_ocv = 3.5, min_current_ocv = 3.5; // Current OCV of the battery (e.g., volts) */
    float temperature = pkm->Cell_T.t0 * 0.01; /*  Battery temperature (e.g., -4.5 degrees Celsius) */

    float fOcvSOC = 0;

    float FlashR_estimated_soc;
/*     float FlashW_estimated_soc = 0.15; */

    int data_length = sizeof(ocv_data[0]) / sizeof(ocv_data[0][0]);

    /*  Interpolate OCV data based on temperature */
    int temperature_index;

    uint8  buffer[SIZE_ABLE_WRITE_SOC];

    float Current=(pkm->Current.First)/100;

    if(((Current>=10) || (Current<=-10)))
    {
    	Sys_sec_pause_timer();
    	bTimerConditionFlag=0;
    	Low_current_condition=0;
    }

#define INIT_LOW_CURR_CHECKING_TIME 300/* 3sec */
#define SECOND_LOW_CURR_CHECKING_TIME 3000/* 10sec */

    else if((Current<10 && Current>-10)&&(bTimerConditionFlag==0)&&(current_ocv>=ocv_data[(int)((temperature + 20) / 10)][21-3]))
    {
    	Low_current_condition++;
    	if(Low_current_condition>INIT_LOW_CURR_CHECKING_TIME)/* 1000)//init checking for 10sec */
    	{
    		Sys_sec_start_timer();
    		bTimerConditionFlag = 1;
    		Low_current_condition = 0;
    	}
    }
    else if(bTimerConditionFlag)
    {
    	Low_Curr_timer = Sys_sec_stop_timer();
    	if(Low_Curr_timer>SECOND_LOW_CURR_CHECKING_TIME)/* 7200)//2hours low current condition checking */
    	{
    		fOcvSOC = interpolate_soc(current_ocv, ocv_data[(int)((temperature + 20) / 10)], soc_data, data_length, temperature);
    		Sys_sec_pause_timer();/* reset the timer */
    		Sys_sec_start_timer();
    		bTimerConditionFlag++;
    	}
    	else
    	{
    		NULL;
    	}
    }
    else
    {
    	NULL;
    };

    if(bTimerConditionFlag>=2)/* if 90% over */
    {
    	batteryInfo.battery_soc =fOcvSOC;
    	bTimerConditionFlag=0;
    	WFlashFlag=1;
    };

    if((WFlashFlag==1)||(fabs(batteryInfo.battery_soc - batteryInfo_temp.battery_soc) >= 0.05)||(batteryInfo.battery_soc==SOC_MIN)||(batteryInfo.battery_soc==SOC_MAX))
    {
    	if(batteryInfo.battery_soc!=batteryInfo_temp.battery_soc)
    	{
    		/* xxxx writeBatteryInfo(&batteryInfo); */
    		batteryInfo_temp = batteryInfo;
    	}
    	else
    	{
    		NULL;
    	};
    	WFlashFlag=0;
    };
}

void updateSOC() {
	PK_MASTERt* pkm = &ga_pkStore.master;

	float SamplingTimeSocEst = 0.00027777778;/* 1/3600 */
	float Sampling10msec = 0.01;/* 1/3600 */

	/*  Internal logic to generate a simulated current value */
    /*  In a real system, replace this with actual current measurement logic */
	float current = (float)(pkm->Current.First) / 100; /*  Assuming a current of mA -> A */

    /*  Assume battery capacity in Ah (should be set based on actual battery specifications) */
    double batteryCapacity = BATT_CAPACITY*TIME_VAR_HOUR*TIME_VAR_mSEC; /*  Assuming a capacity of 20 Ah */

    float temperature = pkm->Cell_T.t0 * 0.01f;

    /*  Get the current SOC directly from a global variable (assumed to be declared) */

    /*  Implement SOC update logic here based on the current SOC and current */
    /*  Example: Calculate newSOC based on the current SOC and current */
    /* float newSOC = batteryInfo.battery_soc - (0.01 / batteryCapacity) * current*temperatureCoefficients[(int)((temperature + 20) / 10)]*capacityCoefficients[(int)((temperature + 20) / 10)]; // Assuming 0.01 seconds */

    float newSOC;
    if(!App_Fet_status())
    {
    	newSOC = batteryInfo.battery_soc - (float)(current / batteryCapacity); /*  Assuming 0.01 seconds */
    }
    else
    	newSOC = batteryInfo.battery_soc;

    newSOC = newSOC;
    /*  Ensure that SOC does not go below 0% or above 100% */
    if (newSOC < 0.0f) {
        newSOC = 0.0;
    } else if (newSOC > 1.0f) {
        newSOC = 1.0;
    }

    /*  Update the SOC directly in the global variable */
    batteryInfo.battery_soc = newSOC;
	if (current > 0)
	{
		ChargeCap = ChargeCap + current * Sampling10msec * SamplingTimeSocEst;        /* (+) is charging: unit AH    //++ 부호 반대로 수정함 */
	} else if (current < 0)
	{
		DischargeCap = DischargeCap + current * Sampling10msec * SamplingTimeSocEst;  /* (-) is discharging: unit AH */
	} else {
		NULL;
	};
}

float App_Capacity_Charge(void){
	float temp=0;
	temp = ChargeCap;
	return temp;
}

float App_Capacity_Discharge(void){
	float temp=0;
	temp = DischargeCap;
	return temp;
}

void WriteSOC(float WriteSOC){
	double _soc=100*(double)WriteSOC;
	batteryInfo.battery_soc = WriteSOC;
	AppSOC_OnlyResetSave(_soc);
}

float ReadSOC(void){
	float temp;
	temp = batteryInfo.battery_soc;
	return temp;
}

static float g_total_charge    = 0.0f;
static float g_total_discharge = 0.0f;
static float g_soc_start       = 0.0f;
static float SOC_full_value	= 1000000.0f;
static float SOC_full_value_limit= 100.00f;

extern void AppSOC_Update(void)
{
	PK_MASTERt*  pkm  = &ga_pkStore.master;
	PK_SETTINGt* pset = &ga_pkStore.flashset.Setting;
	float sumC, sumD;
	float soh = AppSOH_GetStart() * 0.01f;   /* 100% -> 1할로 변경 */
    float soc, soc_add,soc_add2,soc_temp,soc_temp2, current;
    double batteryCapacity = BATT_CAPACITY*TIME_VAR_HOUR*TIME_VAR_mSEC; /*  Assuming a capacity of 20 Ah */

    current = (float)(pkm->Current.First) / 100; /*  Assuming a current of mA -> A */
	sumC = g_Current.sum_charge;
	sumD = g_Current.sum_discharge;

	soc_add2 = (float)((current / batteryCapacity)* 100.0f);

	soc_add = (((g_total_charge + sumC - (g_total_discharge + sumD)) / (ga_Global.Qstd * soh)) * 100.0f);   //0 ~ 100 %로 누적 %

//	if(soc < SOC_full_value){
//		soc = g_soc_start + soc_add;}
//	else{
//		soc = SOC_full_value;
//	}

//	soc = g_soc_start + soc_add;

//	soc_temp = gp_FlashBms->soc + soc_add;

	soc_temp2 = gp_FlashBms->soc + soc_add2;

	if(0 <= soc_temp2 && soc_temp2 < SOC_full_value_limit){
//		soc = g_soc_start + soc_add;}
		soc = soc_temp2;}
	else if(soc_temp2 >= SOC_full_value_limit){
		soc = SOC_full_value_limit;}
	else{
		soc = 0;}

	pkm->Condition1.SOC = (soc * 100.0f);  /* x 0.01 scale */
	pkm->Condition1.SOC += (ga_pkStore.flashset.PackOffset[EPACK_SOC][0] * 0.01f);
	AppSensor_CurrentSumClear();

	g_total_charge    += sumC;
	g_total_discharge += sumD;
	gp_FlashBms->total_charge    += sumC;
	gp_FlashBms->total_discharge += sumD;
	gp_FlashBms->soc = soc;
}

extern void AppSOC_SetStart(float _init_soc)
{
	g_soc_start = _init_soc;
}
extern void AppSOC_ResetSave(float _soc)
{
	g_soc_start   = _soc;

	g_total_charge    = 0.0;
	g_total_discharge = 0.0;
	AppSensor_CurrentSumClear();

	/* cf> total_xxx 는 분리해서 clear할 필요성 있음 */
	gp_FlashBms->soc = _soc;
	gp_FlashBms->total_charge    = 0.0;
	gp_FlashBms->total_discharge = 0.0;
	FlashBms_Save();
}
extern void AppSOC_OnlyResetSave(float _soc)
{
	g_soc_start   = _soc;

	g_total_charge    = 0.0;
	g_total_discharge = 0.0;
	AppSensor_CurrentSumClear();

	/* cf> total_xxx 는 분리해서 clear할 필요성 있음 */
	gp_FlashBms->soc = _soc;
	FlashBms_Save();
}

