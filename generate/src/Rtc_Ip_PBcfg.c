/*==================================================================================================
* Project : RTD AUTOSAR 4.7
* Platform : CORTEXM
* Peripheral : Stm_Pit_Rtc_Emios
* Dependencies : none
*
* Autosar Version : 4.7.0
* Autosar Revision : ASR_REL_4_7_REV_0000
* Autosar Conf.Variant :
* SW Version : 3.0.0
* Build Version : S32K3_RTD_3_0_0_P01_D2303_ASR_REL_4_7_REV_0000_20230331
*
* Copyright 2020 - 2023 NXP Semiconductors
*
* NXP Confidential. This software is owned or controlled by NXP and may only be
* used strictly in accordance with the applicable license terms. By expressly
* accepting such terms or by downloading, installing, activating and/or otherwise
* using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms. If you do not agree to be
* bound by the applicable license terms, then you may not retain, install,
* activate or otherwise use the software.
==================================================================================================*/
/**
 *   @file       Rtc_Ip_PBcfg.c
 *
 *   @addtogroup rtc_ip Rtc IPL
 *
 *   @{
 */

/*==================================================================================================*/
#ifdef __cplusplus
extern "C"{
#endif

 /*==================================================================================================
 *                                         INCLUDE FILES
 * 1) system and project includes
 * 2) needed interfaces from external units
 * 3) internal and external interfaces from this unit
 *================================================================================================*/
#include "Rtc_Ip_PBcfg.h"
/*==================================================================================================
 *                              SOURCE FILE VERSION INFORMATION
 *================================================================================================*/
#define RTC_IP_VENDOR_ID_PBCFG_C                    43
#define RTC_IP_AR_RELEASE_MAJOR_VERSION_PBCFG_C     4
#define RTC_IP_AR_RELEASE_MINOR_VERSION_PBCFG_C     7
#define RTC_IP_AR_RELEASE_REVISION_VERSION_PBCFG_C  0
#define RTC_IP_SW_MAJOR_VERSION_PBCFG_C             3
#define RTC_IP_SW_MINOR_VERSION_PBCFG_C             0
#define RTC_IP_SW_PATCH_VERSION_PBCFG_C             0
/*==================================================================================================
 *                                      FILE VERSION CHECKS
 *================================================================================================*/
#if (RTC_IP_VENDOR_ID_PBCFG_C != RTC_IP_VENDOR_ID_PBCFG_H)
    #error "Rtc_Ip_PBcfg.c and Rtc_Ip_PBcfg.h have different vendor ids"
#endif
/* Check if this header file and header file are of the same Autosar version */
#if ((RTC_IP_AR_RELEASE_MAJOR_VERSION_PBCFG_C != RTC_IP_AR_RELEASE_MAJOR_VERSION_PBCFG_H) || \
     (RTC_IP_AR_RELEASE_MINOR_VERSION_PBCFG_C != RTC_IP_AR_RELEASE_MINOR_VERSION_PBCFG_H) || \
     (RTC_IP_AR_RELEASE_REVISION_VERSION_PBCFG_C != RTC_IP_AR_RELEASE_REVISION_VERSION_PBCFG_H) \
    )
    #error "AutoSar Version Numbers of Rtc_Ip_PBcfg.c and Rtc_Ip_PBcfg.h are different"
#endif
/* Check if this header file and header file are of the same Software version */
#if ((RTC_IP_SW_MAJOR_VERSION_PBCFG_C != RTC_IP_SW_MAJOR_VERSION_PBCFG_H) || \
     (RTC_IP_SW_MINOR_VERSION_PBCFG_C != RTC_IP_SW_MINOR_VERSION_PBCFG_H) || \
     (RTC_IP_SW_PATCH_VERSION_PBCFG_C != RTC_IP_SW_PATCH_VERSION_PBCFG_H) \
    )
    #error "Software Version Numbers of Rtc_Ip_PBcfg.c and Rtc_Ip_PBcfg.h are different"
#endif
/*================================================================================================*/

/*==================================================================================================
 *                                       GLOBAL VARIABLES
 *================================================================================================*/
#define GPT_START_SEC_CODE
#include "Gpt_MemMap.h"
#define GPT_STOP_SEC_CODE
#include "Gpt_MemMap.h"

/*==================================================================================================
 *                                       GLOBAL CONSTANTS
 *================================================================================================*/

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
 *================================================================================================*/
#define GPT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Gpt_MemMap.h"
const Rtc_Ip_ConfigType RTC_0_InitConfig_PB =
{
    /** @brief RTC Freeze Enable */
    (boolean)(FALSE),
    /** @brief DivBy512 Prescaler enable */
    (boolean)(FALSE),
    /** @brief DivBy32 Prescaler enable */
    (boolean)(FALSE),
    /** @brief RTC Clock Source */
    RTC_IP_CLOCK_SOURCE_1,
     /** @brief RTC callback name */
    NULL_PTR,
     /** @brief RTC callbackparam  */
    (uint8)0,
     /** @brief RTC channelMode  */
    RTC_IP_CH_MODE_ONESHOT
};
#define GPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Gpt_MemMap.h"
/*==================================================================================================
 *                                       LOCAL VARIABLES
 *================================================================================================*/

/*==================================================================================================
 *                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 *================================================================================================*/

/*==================================================================================================
 *                                       LOCAL MACROS
 *================================================================================================*/

/*==================================================================================================
 *                                      LOCAL CONSTANTS
 *================================================================================================*/

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
 *================================================================================================*/

/*==================================================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
 *================================================================================================*/

#ifdef __cplusplus
}
#endif /*RTC_IP_PBCFG_C*/
/** @} */
