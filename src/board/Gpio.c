#include "Gpio.h"
//#include "Emios_Icu_Ip.h"

#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
//#include "Led.h"
//void GpioSw1_Callback(void)
//{
//    Led_Toggle(E_LED_BLUE);
//}
//void GpioSw2_Callback(void)
//{
//    Led_Toggle(E_LED_GREEN);
//}

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool Gpio_Init(void)
{
	static uint8_t singletone = false;
	if( !singletone )
	{
		singletone = true;
	}

//	//## emios icu 1번모듈 인터럽트 초기화
//	for (uint8 ii = 0; ii < eMios_Icu_Ip_1_Config_PB.nNumChannels; ++ii) {
//		Emios_Icu_Ip_EnableEdgeDetection(GPIO_EMIOS_ICU_INST, (*eMios_Icu_Ip_1_Config_PB.pChannelsConfig)[ii].hwChannel);
//		Emios_Icu_Ip_EnableNotification( GPIO_EMIOS_ICU_INST, (*eMios_Icu_Ip_1_Config_PB.pChannelsConfig)[ii].hwChannel);
//	}

	return true;
}


//############################################################# EIS 관련 GPIO
//## Input
extern boolean GpioEis_GetSuccess(void)
{
	return Siul2_Dio_Ip_ReadPin(EIS_SUCCESS_TXBMS_PORT, EIS_SUCCESS_TXBMS_PIN) == STD_HIGH ? true : false;
}
extern boolean GpioEis_GetReady(void)
{
	return Siul2_Dio_Ip_ReadPin(EIS_READY_TXBMS_PORT, EIS_READY_TXBMS_PIN) == STD_HIGH ? true : false;
}
extern boolean GpioEis_GetBusy(void)
{
	return Siul2_Dio_Ip_ReadPin(EIS_BUSY_TXBMS_PORT, EIS_BUSY_TXBMS_PIN) == STD_HIGH ? true : false;
}
//## Output / Input
extern boolean GpioEis_GetStop(void)
{
	return Siul2_Dio_Ip_ReadPin(EIS_STOP_RXBMS_PORT, EIS_STOP_RXBMS_PIN) == STD_HIGH ? true : false;
}
extern boolean GpioEis_GetStart(void)
{
	return Siul2_Dio_Ip_ReadPin(EIS_START_RXBMS_PORT, EIS_START_RXBMS_PIN) == STD_HIGH ? true : false;
}
extern boolean GpioEis_GetEmg(void)
{
	return Siul2_Dio_Ip_ReadPin(EIS_EMG_RXBMS_PORT, EIS_EMG_RXBMS_PIN) == STD_HIGH ? true : false;
}
extern void GpioEis_SetStop(uint8 _value)
{
	Siul2_Dio_Ip_WritePin(EIS_STOP_RXBMS_PORT, EIS_STOP_RXBMS_PIN, _value);
}
extern void GpioEis_SetStart(uint8 _value)
{
	Siul2_Dio_Ip_WritePin(EIS_START_RXBMS_PORT, EIS_START_RXBMS_PIN, _value);
}
extern void GpioEis_SetEmg(uint8 _value)
{
	Siul2_Dio_Ip_WritePin(EIS_EMG_RXBMS_PORT, EIS_EMG_RXBMS_PIN, _value);
}


//extern void GpioSwitch_EnableAll(void)
//{
//	for (uint8 ii = 0; ii < eMios_Icu_Ip_1_Config_PB.nNumChannels; ++ii) {
//		Emios_Icu_Ip_EnableInterrupt(GPIO_EMIOS_ICU_INST, (*eMios_Icu_Ip_1_Config_PB.pChannelsConfig)[ii].hwChannel);
//	}
//}
//extern void GpioSwitch_DisableAll(void)
//{
//	for (uint8 ii = 0; ii < eMios_Icu_Ip_1_Config_PB.nNumChannels; ++ii) {
//		Emios_Icu_Ip_DisableInterrupt(GPIO_EMIOS_ICU_INST, (*eMios_Icu_Ip_1_Config_PB.pChannelsConfig)[ii].hwChannel);
//	}
//}

extern void Gpio_BmicReset(uint8_t _value)
{
	Siul2_Dio_Ip_WritePin(BMIC_RESET_PORT, BMIC_RESET_PIN, _value);
}
extern void Gpio_BmicCS(uint8_t _value)
{
	Siul2_Dio_Ip_WritePin(BMIC_CS_PORT, BMIC_CS_PIN, _value);
}

extern void Gpio_SbcCS(uint8_t _value)
{
	Siul2_Dio_Ip_WritePin(LPSPI0_PCS0_PORT, LPSPI0_PCS0_PIN, _value);
}
extern void Gpio_KL30B_PC(uint8_t _value)
{
	Siul2_Dio_Ip_WritePin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN, _value);
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Gpio(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
		case 'M':
		case ' ': {
			mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
			mprint("%s", "# switch>   1: enable all     2: disable all                \r\n");
			mprint("%s", "# bmic reset  > Q:ON          W:OFF                         \r\n");
			mprint("%s", "# bmic cs     > E:ON          R:OFF                         \r\n");
			mprint("%s", "# KL30B Power > A:ON          S:OFF                         \r\n");
			mprint("%s", "# \r\n----------------- M: Menu   X: Exit ------------------\r\n");
		} break;

		//#####
		case 'Q':
			{
				Gpio_BmicReset(ON);
				mprint("%s", "\t bmic reset enable  \r\n");
			}
			break;
		case 'W':
			{
				Gpio_BmicReset(OFF);
				mprint("%s", "\t bmic reset disable  \r\n");
			}
			break;
		case 'E':
			{
				Gpio_BmicCS(ON);
				mprint("%s", "\t bmic cs enable  \r\n");
			}
			break;
		case 'R':
			{
				Gpio_BmicCS(OFF);
				mprint("%s", "\t bmic cs disable  \r\n");
			}
			break;
		case 'A':
			{
				Gpio_KL30B_PC(ON);
				mprint("%s", "\t KL30B Power enable  \r\n");
			}
			break;
		case 'S':
			{
				Gpio_KL30B_PC(OFF);
				mprint("%s", "\t KL30B Power disable  \r\n");
			}
			break;

		//#####
		case '1':
			{
//				GpioSwitch_EnableAll();
//				mprint("%s", "\t enable all \r\n");
			}
			break;

		case '2':
			{
//				GpioSwitch_DisableAll();
//				mprint("%s", "\t disable all \r\n");
			}
			break;

            //###########################
            case 'X': return 'M';  //Exit
        } // switch(toupper(key))

        mprint("%s", "Select> ");
        key = DUart_WaitCharBlocking();
        mprint("%c \r\n", key);
    } // while( true )
}
//############################################################# end Manage
#endif
