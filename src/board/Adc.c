#include "Adc.h"
#include "Adc_Sar_Ip.h"

/* #define ADC_SAR_USED_CH                 48U */
/* #define ADC_SAR_USED_CH_1               34U */

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
static uint8_t g_instAdc;

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
uint16 g_measureAnalog[ADC_MAX_CH];
/* Chnnel 1 ADC read Call-back interrupt routine */
/* Chnnel 0 ADC read Call-back interrupt routine */

void Adc1EndNormal_Callback(void)
{
	g_measureAnalog[ADC_IDX_FET_TEMPERATURE] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_1, ADC_CH_VAR_RESISTOR);
	g_measureAnalog[ADC_IDX_CSO1_2ED2410] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_1, ADC_CH_CSO1_2ED2410);/* Current sesnor */
	g_measureAnalog[ADC_IDX_TMPO_2ED2410] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_1, ADC_CH_TMPO_2ED2410);/* Temperature sensor */
}

/*
void Adc0EndInject_Callback(void)
{
	NULL;
}
*/

void Adc0EndNormal_Callback(void)
{

	g_measureAnalog[ADC_IDX_KL30B] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_0, ADC_CH_KL30B);
	g_measureAnalog[ADC_IDX_KL30] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_0, ADC_CH_KL30);


/* printlog("\t normal %d (%.4f V) \r\n", data1, (double)((data1 * 3.3f) / 16383.0f)); */
/* 	printlog("\t normal %d (%.4f V) \r\n", data1, (double)((data1 * 5.0f) / 4095.0f)); */
/* 	printlog("\t normal %d (%.4f V) \r\n", data1, (5.0f / 4095.0f)); */
}
/*
void Adc1EndInject_Callback(void)
{
	NULL;
	data1 = Adc_Sar_Ip_GetConvData(g_instAdc, ADC_CH_TEST_VOLT);
    printlog("\t inject %d (%.4f V) \r\n", data1, (double)((data1 * 3.3f) / 16383.0f));
	printlog("\t inject %d (%.4f V) \r\n", data1, (double)((data1 * 5.0f) / 4095.0f));
}
*/

void ADC_Read(void)
{
	g_measureAnalog[ADC_IDX_FET_TEMPERATURE] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_1, ADC_CH_VAR_RESISTOR);
	g_measureAnalog[ADC_IDX_CSO1_2ED2410] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_1, ADC_CH_CSO1_2ED2410);/* Current sesnor */
	g_measureAnalog[ADC_IDX_TMPO_2ED2410] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_1, ADC_CH_TMPO_2ED2410);/* Temperature sensor */

	g_measureAnalog[ADC_IDX_KL30B] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_0, ADC_CH_KL30B);
	g_measureAnalog[ADC_IDX_KL30] = Adc_Sar_Ip_GetConvData(ADC_CHNNEL_0, ADC_CH_KL30);
}
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool Adc_Init(uint8_t _inst)
{
	int ii;
	StatusType status;

	static uint8_t singletone = false;
	if( !singletone )
	{
		singletone = true;
		g_instAdc  = _inst;

	}

	/* Call Calibration function multiple times, to mitigate instability of board source */
	for (ii = 0; ii < 5; ++ii)
	{
		status = (StatusType) Adc_Sar_Ip_DoCalibration(g_instAdc);
		if(status == E_OK)
		{
			break;
		}
	}

	Adc_Sar_Ip_EnableNotifications(g_instAdc, ADC_SAR_IP_NOTIF_FLAG_NORMAL_ENDCHAIN | ADC_SAR_IP_NOTIF_FLAG_INJECTED_ENDCHAIN);
	return true;
}


/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Adc(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
		case 'M':
		case ' ': {
			mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
			mprint("%s", "# ADC> 1: Nomal     2: Injected                                 \r\n");
			mprint("%s", "# \r\n");
			mprint("%s", "#    > A: Nomal  ADC loop 0.5s [exit:'x'] \r\n");
			mprint("%s", "#    > B: Inject ADC loop 0.5s [exit:'x'] \r\n");
			mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
		} break;

		/* ##### */
		case '1':
			{
				Adc_Sar_Ip_StartConversion(g_instAdc, ADC_SAR_IP_CONV_CHAIN_NORMAL);
			}
			break;

		case '2':
			{
				Adc_Sar_Ip_StartConversion(g_instAdc, ADC_SAR_IP_CONV_CHAIN_INJECTED);
			}
			break;

		case 'A':
			while (!DUart_IsRxChar('x'))
			{
				Adc_Sar_Ip_StartConversion(g_instAdc, ADC_SAR_IP_CONV_CHAIN_NORMAL);
				Delay_ms(450);
			}
			break;

		case 'B':
			while (!DUart_IsRxChar('x'))
			{
				Adc_Sar_Ip_StartConversion(g_instAdc, ADC_SAR_IP_CONV_CHAIN_INJECTED);
				Delay_ms(450);
			}
			break;

            /* ########################### */
            case 'X': return 'M';  /* Exit */
        } /*  switch(toupper(key)) */

        mprint("%s", "Select> ");
        key = DUart_WaitCharBlocking();
        mprint("%c \r\n", key);
    } /*  while( true ) */
}
/* ############################################################# end Manage */
#endif
