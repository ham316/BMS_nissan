/*
*   (c) Copyright 2022 NXP
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms.  By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms.  If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
*
*   THIS SOFTWARE IS PROVIDED BY NXP "AS IS" AND ANY EXPRESSED OR
*   IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
*   OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
*   IN NO EVENT SHALL NXP OR ITS CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
*   INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
*   (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
*   SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
*   HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
*   STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
*   IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
*   THE POSSIBILITY OF SUCH DAMAGE.
*
*   This file contains sample code only. It is not part of the production code deliverables.
*/
/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Wkup.h"
#include "Clock_Ip.h"
#include "Power_Ip.h"
#include "Power_Ip_DCM_GPR.h"
#include "Wkpu_Ip.h"
#include "Rtc_Ip.h"
#include "../src/_global.h"

#define WKPU_INST      			0U   /*!< WKPU instance used - 0  */

#define RTC_INST      			0U   /*!< RTC instance used - 0  */

/*==================================================================================================
*                                     EXTERN DECLARATIONS
==================================================================================================*/
extern void undefined_handler(void);
static void Wkup_FastWkupBootAddress(void);
/*==================================================================================================
*                                     MODULE PREPROCESSOR
==================================================================================================*/

/*==================================================================================================
*                                      MODULE TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
/* standby ram end address */
static const uint32 Standby_Stack_StartAddr = 0x20408000;

uint32 SleepTime = 1;

/* FastStandby Boot VectorTable should be placed in flash to avoid miss after entering standby */
/* Power FastStandby Boot Base Address should be input the address of FastWkupBootVectorTable */
__attribute__ ((section(".fast_wkup_boot_vector"))) uint32 const FastWkupBootVectorTable[] =
{
	(const uint32 )Standby_Stack_StartAddr, /* Set SP after fast wake up  */
    (const uint32 )((uint32 *)&Wkup_FastWkupBootAddress), /* Reset_Hardler after fast wake up */
    (const uint32 )((uint32 *)&undefined_handler), /* undefined_handler after fast wake up */
};

/**
* @brief     This function to show MCU what need to do after fast wake up.
* @details   First, you can modify FIRC clock(FIRC default is 24MHz).
*			 However, you can add your code at here. MCU need to jump to Reset_Handler to initialize the MCU.
* @param[in] None
*
* @return    void
**/
static void Wkup_FastWkupBootAddress(void)
{
	/*FIRC is 24M after wakeup. Change FIRC to 48M by bare metal code.*/
	if(((IP_CONFIGURATION_GPR->CONFIG_REG_GPR & CONFIGURATION_GPR_CONFIG_REG_GPR_APP_CORE_ACC_MASK) >> CONFIGURATION_GPR_CONFIG_REG_GPR_APP_CORE_ACC_SHIFT) == 5u)
	{
		/* FIRC Divider to 1 */
		IP_CONFIGURATION_GPR->CONFIG_REG_GPR = CONFIGURATION_GPR_CONFIG_REG_GPR_APP_CORE_ACC(5) | CONFIGURATION_GPR_CONFIG_REG_GPR_FIRC_DIV_SEL(3);
	}

	/* Customer can add their self code at here
	   Write your code here */

	/*Jump to Reset_Handler to initialize the MCU.*/
	__asm("bl Reset_Handler");
}

void Wkup_Time_write(uint32 wSleepTime)
{
	SleepTime = wSleepTime;
}
/**
* @brief     This function to show how to config modules of wakeup.
* @details   This function includes normal wakeup configuration.
* @param[in] None
*
* @return    void
**/
void Wkup_Config(void)
{
	/* WKPU configuration */
	Wkpu_Ip_Init(WKPU_INST, &Wkpu_Ip_Config_PB);
	Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[0].hwChannel);
	Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[1].hwChannel);

	/* Init RTC and RTC_0_InitConfig_PB is config tool generated */
	Rtc_Ip_Init(RTC_INST, &RTC_0_InitConfig_PB);

	/* Disables the API functionality
       Clears the API interrupt flag*/
	Rtc_Ip_StopTimer(RTC_INST);

	/* Sets the timeout value (in RTCC - APIVAL)
       Enables API functionality (RTCC - APIEN). */
//	Rtc_Ip_StartTimer(RTC_INST, RTC_API_TIME);//RTC_API_TIME = 35000 * sec
	Rtc_Ip_StartTimer(RTC_INST, SleepTime*35000);//RTC_API_TIME = 35000 * sec
}

/*!
 * @brief Set clock and other modules configuration before entering standby.
 *
 * This function sets system to target wakeup configuration; It sets the
 * clock, wakeup, and other modules registers for wakeup reqirement change.
 *
 * @return void
 *
 */
void Wkup_EnterStandby(void)
{

	/* Sys deinit before sleep*/
	Systick_DeInit();

	/* Switch to FRIC clock */
	Clock_Ip_Init(&Clock_Ip_aClockConfig[1]);

	Wkup_Config();

#if (1 == WKUP_USE_FAST)
	/* Enable STANDBY IO configurations and Enter Standby Mode. Fast exit from standby after generating wake up event */
	Power_Ip_SetMode(&Power_Ip_aModeConfigPB[2]);
#else
	/* Enable STANDBY IO configurations and Enter Standby Mode. Normal exit from standby after generating wake up event */
	Power_Ip_SetMode(&Power_Ip_aModeConfigPB[1]);
#endif
}

