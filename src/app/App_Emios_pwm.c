/*
 * App_Emios_pwm.c
 *
 *  Created on: 2025. 4. 16.
 *      Author: HANTA
 */

/*
#include "App_Emios_pwm.h"
#include "Clock_Ip.h"

#define EMIOS_PWM_INSTANCE       (0U)
#define EMIOS_PWM_CHANNEL        (2U)  // PTD5와 연결된 EMIOS 채널

//Emios_Pwm_Ip_PwmModeType Emios_Pwm_Ip_xConfigPB;
//Emios_Mcl_Ip_ConfigType Emios_Mcl_Ip_0_Config_VS_0;

void Init_Emios_PWM(void)
{
	Emios_Pwm_Ip_InitChannel(EMIOS_PWM_INSTANCE, &Emios_Pwm_Ip_I0_Ch2);
//    Emios_Pwm_Ip_StartChannel(EMIOS_PWM_INSTANCE, EMIOS_PWM_CHANNEL);
}

void Set_PWM_Frequency(uint32_t frequencyHz)
{
    Emios_Pwm_Ip_SetPeriod(EMIOS_PWM_INSTANCE, EMIOS_PWM_CHANNEL, (uint16)(1000000UL / frequencyHz));
}

void Set_PWM_Duty(uint8_t dutyPercent)
{
    Emios_Pwm_Ip_SetDutyCycle(EMIOS_PWM_INSTANCE, EMIOS_PWM_CHANNEL, dutyPercent);
}
*/


//void Init_Emios_Mcl(void)
//{
////	Emios_Mcl_Ip_Init(EMIOS_PWM_INSTANCE, &Emios_Mcl_Ip_0_Config_BOARD_INITPERIPHERALS);
//////    Emios_Pwm_Ip_StartChannel(EMIOS_PWM_INSTANCE, EMIOS_PWM_CHANNEL);
////}
//
////
////void Init_Emios_Mcl(void)
////{
////    /* eMIOS1 클럭 활성화 */
//    Clock_Ip_NameType eMios1Clock = CLOCK_IP_HAS_EMIOS0_CLK;
//    Clock_Ip_StatusType clockStatus;
////
////    clockStatus = Clock_Ip_EnableModuleClock(eMios1Clock);
//    Clock_Ip_EnableModuleClock(eMios1Clock);
////    if (clockStatus != CLOCK_IP_SUCCESS)
////    {
////        /* 클럭 활성화 실패 처리 */
//////        printlog("eMIOS1 clock enable failed with status: %d\r\n", clockStatus);
////        return;
////    }
////
//   /* eMIOS 설정 구조체 */
//	Emios_Mcl_Ip_ConfigType emiosConfig;
//    Emios_Ip_MasterBusConfigType masterBusConfig[1]; /* 필요한 마스터 버스 채널 수에 따라 조정 */
//    Emios_Ip_GlobalConfigType globalConfig;
//
/////*
////     글로벌 설정 초기화
////    globalConfig.allowDebugMode = TRUE;
////    globalConfig.clkDivVal = 0U;  클럭 분주비 설정 (필요에 따라 조정)
////    globalConfig.enableGlobalTimeBase = TRUE;
////
////     마스터 버스 설정 (예시)
////    masterBusConfig[0].hwChannel = 0U;  채널 번호
////    masterBusConfig[0].masterMode = EMIOS_IP_MC_UP_COUNTER_END;  카운터 모드
////    masterBusConfig[0].masterBusPrescaler = 0U;  채널 프리스케일러
////    masterBusConfig[0].allowDebugMode = TRUE;
////    masterBusConfig[0].defaultPeriod = 80000U;  80MHz 클럭 기준, 1ms 주기
////    masterBusConfig[0].offsetStartValue = 0U;
////*/
//
//    /* eMIOS 설정 구조체 설정 */
//    emiosConfig.emiosGlobalConfig = &globalConfig;
//    emiosConfig.masterBusConfig = &masterBusConfig;
////    emiosConfig.channelsNumber = 0U; /* 설정할 채널 수 */
//#if (STD_ON == EMIOS_IP_MULTICORE_IS_AVAILABLE)
//    emiosConfig.instanceCoreNumber = 0U; /* 멀티코어 환경에서 사용할 코어 번호 */
//#endif
//
//    /* eMIOS1 초기화 */
////    PCC->PCCn[PCC_eMIOS0_INDEX] |= PCC_PCCn_CGC_MASK;
//    Emios_Ip_CommonStatusType status;
//    status = Emios_Mcl_Ip_Init(0U, &emiosConfig); /* 1U는 eMIOS1 인스턴스를 의미 */
//
//    if (status != EMIOS_IP_COMMON_STATUS_SUCCESS)
//    {
//        /* 초기화 실패 처리 */
////        printlog("eMIOS1 initialization failed with status: %d\r\n", status);
//    }
//}
