/*==================================================================================================
*   Project              : RTD AUTOSAR 4.7
*   Platform             : CORTEXM
*   Peripheral           : S32K3XX
*   Dependencies         : none
*
*   Autosar Version      : 4.7.0
*   Autosar Revision     : ASR_REL_4_7_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 3.0.0
*   Build Version        : S32K3_RTD_3_0_0_D2303_ASR_REL_4_7_REV_0000_20230331
*
*   Copyright 2020 - 2023 NXP Semiconductors
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

/**
*   @file main.c
*
*   @addtogroup main_module main moduleq documentation
*   @{
*/
/* Including necessary configuration files. */
#include "Mcal.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "Lpuart_Uart_Ip.h"
#include "Lpuart_Uart_Ip_Irq.h"
#include "Clock_Ip.h"
#include "IntCtrl_Ip.h"
#include "Lpspi_Ip.h"
//#include "FlexCAN_Ip.h"
#include "FlexCAN_Ip_HwAccess.h"
#include "Adc_Sar_Ip.h"
//#include "Bsp_Init.h"
#include "Pit_Ip.h"
//#include "Emios_Icu_Ip.h"
#include "Power_Ip.h"
#include "CDD_Sbc_fs26_Regs.h"
#include "C40_Ip_Cfg.h"
#include "C40_Ip.h"

#include "_global.h"
#include "_manager.h"
#include "board/_include.h"
#include "sensor/_include.h"
#include "app/_include.h"
#include "ConPC.h"
#include "Protocol.h"

#define DEBUG_10MS_CHECK     (1)

#define USE_BATT_POWER_ON()     Siul2_Dio_Ip_WritePin(KL30B_PC_PORT, KL30B_PC_PIN, 1)
#define USE_BATT_POWER_OFF()    Siul2_Dio_Ip_WritePin(KL30B_PC_PORT, KL30B_PC_PIN, 0)

#if DEBUG_10MS_CHECK
static uint32_t gd_count10ms = 0;
#endif
static void Main_Process(void)
{
//	uint32_t tick;
//	uint32_t tick_sec = Systick_Get();
//	SystemState RT_Status = INITIAL; /* System mode initial */
	PK_MASTERt* pkm = &ga_pkStore.master;
//	USE_BATT_POWER_ON(); /* 최초 시작시 배터리 전원 사용 ON 해줌 */
/*	//MC33772 Init read action - Cell measurement IC warm up
	App_CellvMeasure();
//	Delay_ms(100);
//	Delay_ms(50);
	App_CellvMeasure();
//	Delay_ms(100);
//	Delay_ms(50);
	App_CellvMeasure();
	Temperature_Cell_measure();*/


	AppSOH_SetStart(gp_FlashBms->soh);
	AppSOH_Update();
	AppSOC_SetStart(gp_FlashBms->soc);
	AppSOC_Update(); /* SOH 사용 하므로 SOC 부터 구한다. */

	/* xxxxxxxxxxx pkm->Condition1.SOC = 90.00 * 100.0; */

	uint16_t result=0;
	boolean WD_fresh=0;
	boolean test=0;
	
	App_SOC_Est_Init();
	App_SOC_Est();

	App_SOH_Est_Init();

	while(true)
	{
		if(Task10msFlag == TRUE){
//			if(!SBC_Control_temp.SBC_Stanby){
//			App_CellvMeasure();}
			App_CellvMeasure();
			//Coulomb Counting SOC est
			updateSOC(); /**/

//			updateSystemState(RT_Status);

			Task10msFlag = FALSE;
#if DEBUG_10MS_CHECK
			++gd_count10ms;
#endif
		}
		if(Task100msFlag == TRUE){

//			Sbc_fs26_WdRefresh();
			if(SBC_Control_temp.SBC_SW_Refresh){

				Sbc_fs26_WdRefresh();}

			Task100msFlag = FALSE;
		}
		/* Periodic 100msec + offset 5msec */
		if(Task100msOffsetFlag == TRUE){

//			Siul2_Dio_Ip_TogglePin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN);
			result=Siul2_Dio_Ip_ReadPin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN);
			/*if(result==1){
				Siul2_Dio_Ip_WritePin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN, 0);}
			else{
				Siul2_Dio_Ip_WritePin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN, 1);}*/

			App_AnalogSensing();
			Temperature_Cell_measure();

			/* ## 구현 안된것들 보정 처리 임시 할당 및 구현 */
			AppSOH_Update();
			AppSOC_Update();

			pkm->Condition2.SOC_A = 0.00f * 100;
			pkm->Condition2.DC_R  = 0.00f * 100;
			pkm->Condition2.AC_R  = 0.00f * 100;
			pkm->Condition2.SOC_A += (ga_pkStore.flashset.PackOffset[EPACK_SOC_A][0] * 0.01f);
			pkm->Condition2.DC_R  += (ga_pkStore.flashset.PackOffset[EPACK_DC_R ][0] * 0.01f);
			pkm->Condition2.AC_R  += (ga_pkStore.flashset.PackOffset[EPACK_AC_R ][0] * 0.01f);

			//## 통신 처리
			AppCan_RxProcess();
			AppCan_TxProcess();
/*			if(!SBC_Control_temp.SBC_Stanby){
				AppCan_TxProcess();      데이터 보내면서 감시 값들 셋팅 도미
			}*/
			//## 외부 통신 인터페이스 처리
//			EisCom_RunProcess();
			ConPC_RunProcess();

			App_DiagMain_100ms();

			App_SOC_Est();
//    		Sensor_CellvTemperatureMeasure();
			Temperature_Cell_measure();
//
//			Set_PWM_Frequency(100);
//			Set_PWM_Duty(50);

			Task100msOffsetFlag = FALSE;
		}
		if(Task1000msFlag == TRUE){
			App_SOH_Est();
			App_DiagMain_1000ms();

			Task1000msFlag = FALSE;
			gp_FlashBms->total_sec += 1.0;

#if DEBUG_10MS_CHECK
			printlog(" [10ms, tick]: %ld, %ld \r\n", gd_count10ms, Systick_Get());
#endif
		}

		//++ 테스트 모드
//		MANAGE_INTO_RUN();
	} //while(true)
}

/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
*/
int main(void)
{
    /* Write your code here */
	StatusType status;

	/* FS26_Error status. */
	/* Initialize the Power driver */
	Power_Ip_SetMode(&Power_Ip_aModeConfigPB[0]);

	/* Initialize the Clock driver */
	status = (StatusType) Clock_Ip_Init(&Clock_Ip_aClockConfig[0]);
	while (status != E_OK) {
		status = (StatusType) Clock_Ip_Init(&Clock_Ip_aClockConfig[0]);
	}

	/* Initialize the Systick driver */
	Systick_Init();

    /* Initialize all pins using the Port driver */
	status = (StatusType) Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS0, g_pin_mux_InitConfigArr0);
	Global_Assert(status == E_OK);

    //CAN0 function enable
    Siul2_Dio_Ip_WritePin(CAN0_EN_PORT, CAN0_EN_PIN, 1);
//    Siul2_Dio_Ip_WritePin(CAN0_EN_PORT, CAN0_EN_PIN, 0); //test

    //FS26 CS pin low
    Siul2_Dio_Ip_WritePin(LPSPI0_PCS0_PORT, LPSPI0_PCS0_PIN, 0);

    /* Call OsIf timmer */
    OsIf_Init(NULL_PTR);

	/* Clear RDSS to prevent automatic wake up after setting RDSS during standby */
	Power_Ip_GetResetReason();

    /* Initialize each Spi hardware units using*/
    Spi0_Init(&Lpspi_Ip_DeviceAttributes_SpiExternalDevice_FS26_Instance_0);
    Spi1_Init(&Lpspi_Ip_DeviceAttributes_SpiExternalDevice_MC33772_Instance_0);
    //Spi2_Init(&Lpspi_Ip_DeviceAttributes_SpiExternalDevice_MEMORY_Instance_0);

    status = (StatusType) Lpspi_Ip_Init(&Lpspi_Ip_PhyUnitConfig_SpiPhyUnit_FS26_Instance_0);
    Global_Assert(status == E_OK);
    status = (StatusType) Lpspi_Ip_Init(&Lpspi_Ip_PhyUnitConfig_SpiPhyUnit_MC33772_Instance_1);
    Global_Assert(status == E_OK);
    //status = (StatusType) Lpspi_Ip_Init(&Lpspi_Ip_PhyUnitConfig_SpiPhyUnit_MEMORY_Instance_2);
	//Global_Assert(status == E_OK);

    /*FS26 device init, ASILD device WDG Challenger watchdog mode*/
	/*SBC_FS26_FS_WDW_DC_50C_50O, must be WD refresh within 256msec*/
//	FS26_Init();

    /*SBC disable,Pause for a moment.*/
    /*To check the debugging state.*/
//    Sbc_fs26_DisableWatchdog();
//    Delay_ms(500);

	/* Initialize PIT instance 0 - Channel 0 */
	Pit_Ip_Init(TIMER_PIT_INST0, &PIT_0_InitConfig_PB);

    /* Initialize interrupt */
	status = (StatusType) IntCtrl_Ip_Init(&IntCtrlConfig_0);
	Global_Assert(status == E_OK);

	/* Initialize the Icu driver */
//	status = (StatusType) Emios_Icu_Ip_Init(GPIO_EMIOS_ICU_INST, &eMios_Icu_Ip_1_Config_PB);
//	Global_Assert(status == E_OK);

	status = (StatusType) Adc_Sar_Ip_Init(ADCHWUNIT_0_INSTANCE, &AdcHwUnit_0);
	while (status != E_OK) {
		status = (StatusType) Adc_Sar_Ip_Init(ADCHWUNIT_0_INSTANCE, &AdcHwUnit_0);
	}
	status = (StatusType) Adc_Sar_Ip_Init(ADCHWUNIT_1_INSTANCE, &AdcHwUnit_1);
	while (status != E_OK) {
		status = (StatusType) Adc_Sar_Ip_Init(ADCHWUNIT_1_INSTANCE, &AdcHwUnit_1);
	}

	/* Initializes an UART driver*/
    Lpuart_Uart_Ip_Init(LPUART_UART_IP_INSTANCE_USING_6, &Lpuart_Uart_Ip_xHwConfigPB_6);
    Lpuart_Uart_Ip_Init(LPUART_UART_IP_INSTANCE_USING_4, &Lpuart_Uart_Ip_xHwConfigPB_4);

    /* Initializes an CAN driver*/
	status = (StatusType) FlexCAN_Ip_Init(INST_FLEXCAN_0, &FlexCAN_State0, &FlexCAN_Config0);
	Global_Assert(status == E_OK);

	/* Initialize C40 driver */
	C40_Ip_StatusType status_c40;
	status_c40 = C40_Ip_Init (&fls__configset_InitCfg);//fls_configset//(&C40_Ip_InitCfg);
	Global_Assert(status_c40 == STATUS_C40_IP_SUCCESS);

    //################################################## 초기 셋팅
	Bsp_Init();
	Gpio_Init();
    Led_Init();
    Flash_Init();
	Timer_Init();
    Adc_Init(ADCHWUNIT_1_INSTANCE);
    UartEIS_Init(LPUART_UART_IP_INSTANCE_USING_4);
	Adc_Init(ADCHWUNIT_0_INSTANCE);
    UartPC_Init(LPUART_UART_IP_INSTANCE_USING_6);
    CanPC_Init(INST_FLEXCAN_0);
    AppCan_Init(INST_FLEXCAN_0);

    //FET(EN_2ED2410) HV connection control enable
    //Flexcan function pre define
    App_FetCntl_PowerOff();

    MC33772C_Init();
    Global_Init();
    //################################################## 초기 설정 및 Load
	//## 설정 읽기
	if( !FlashConfig_Load(&ga_pkStore.flashset) )
	{
		printlog("%s", "Flash first load (Default setting save) \r\n");

		PKSet_Init(&ga_pkStore.flashset, true);
		if( !FlashConfig_Save(&ga_pkStore.flashset) )
		{
			printlog("%s", "[ERROR] Default setting save fail!! \r\n");
		}
	}

	Global_UseSettingRefresh();
	//## Bms 저장 값 읽기
//	FlashBms_Load();

	//################### EMIOS_PWM ###############################

//	Init_Emios_Mcl();
//	Init_Emios_PWM();

    PRINT_VERSION();
//	MANAGE_INTO(5);

	//+++++ 시작시간 체크해서 1초 이상 되었는지 검사해서 Delay처리 해주고 초기 CT값 셋팅
//	if (TICK_COMPARE(HAL_GetTick(), tick_start, 990)) {
//		Wait_ms(990);
//	}
//	Adc_SetBaseCT();*/

	Main_Process();

	return 0;
}

/** @} */
