/*
 * App_Analog_sensing.c
 *
 *  Created on: 2023. 8. 7.
 *      Author: USER
 */


#include "App_Analog_sensing.h"

#define ADC_CHNNEL_0 0
#define ADC_CHNNEL_1 1
#define CAN_FACTOR 100
#define NO_ERROR 0

float SecondaryCurrent;
uint16 uPackV_Back=0, uPackV_Front=0;

void App_2410CrrentSensing_measurement(void)
{
	uint8_t Current_Direction = 0;
	uint16 Fetfault=0;

	float ADC_to_Phy = 0.001221*131.57894;

	Fetfault = App_Fet_Diag_read();

	if(Fetfault == NO_ERROR)
	{
		Current_Direction = Siul2_Dio_Ip_ReadPin(DG1_2ED2410_PORT, DG1_2ED2410_PIN);
		SecondaryCurrent = (float)(ADC_to_Phy * g_measureAnalog[ADC_IDX_CSO1_2ED2410]* CAN_FACTOR);

		if(Current_Direction==1)
		{
			SecondaryCurrent = -1*SecondaryCurrent;
		}
		else if(Current_Direction==0)
		{
			NULL;
		}
	}
	else
		SecondaryCurrent=0;/* Set value to 0 when failure occurs */
}

void App_KL30_measurement(void)
{
    /*  Current Data CAN Send */
    /*  Current Data Array */
	/* pkm->Pack_V1.CellStack factor = 0.001 value 1 = 0.001V */
    float CanFactor=100;
    float Adc_to_Volt = 0.001221;
    float PackV_Back;
    float PackV_Front;

    PackV_Back = (float)Adc_to_Volt*g_measureAnalog[ADC_IDX_KL30]*5.53333f*CanFactor;
    uPackV_Back = (uint16)PackV_Back;
    /* ++ 보정 */
    uPackV_Back += (ga_pkStore.flashset.PackOffset[EPACK_KL30L][0] * 0.01f);

	PackV_Front = (float)Adc_to_Volt*g_measureAnalog[ADC_IDX_KL30B]*5.53333f*CanFactor;
	uPackV_Front = (uint16)PackV_Front;
	/* ++ 보정 */
	uPackV_Front += (ga_pkStore.flashset.PackOffset[EPACK_KL30B][0] * 0.01f);
}

void App_AnalogSensing(void)
{
	Adc_Sar_Ip_StartConversion(ADC_CHNNEL_1, ADC_SAR_IP_CONV_CHAIN_NORMAL);
	Adc_Sar_Ip_StartConversion(ADC_CHNNEL_0, ADC_SAR_IP_CONV_CHAIN_NORMAL);

	ADC_Read();

	App_2410CrrentSensing_measurement();
	App_KL30_measurement();
}

float App_CurrentSensor2410(void)
{
	float temp;
	temp = SecondaryCurrent;
	return temp;
}

extern uint16_t App_KL30_read(void)/* Factor 0.01 */
{
	uint16_t temp;
	temp = uPackV_Back;
	return temp;
}
extern uint16_t App_KL30B_read(void)/* Factor 0.01 */
{
	uint16_t temp;
	temp = uPackV_Front;
	return temp;
}
