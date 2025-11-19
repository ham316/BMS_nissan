/*==================================================================================================
*   Project              : RTD AUTOSAR 4.7
*   Platform             : CORTEXM
*   Peripheral           : FS26
*   Dependencies         : 
*
*   Autosar Version      : 4.7.0
*   Autosar Revision     : ASR_REL_4_7_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 2.0.0
*   Build Version        : S32K3_RTD_2_0_0_D2305_ASR_REL_4_7_REV_0000_20230531
*
*   (c) Copyright 2020 - 2023 NXP Semiconductors
*   All Rights Reserved.
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

#ifndef CDD_SBC_FS26_CFG_H
#define CDD_SBC_FS26_CFG_H

/**
*   @file    CDD_Sbc_fs26_Cfg.h
*   @version 2.0.0
*
*   @brief   CDD Sbc_fs26 - Sbc_fs26 configuration header file.
*   @details This file is the header containing all the necessary information for Sbc_fs26
*            module configuration(s).
*   @addtogroup CDD_SBC_FS26_DRIVER
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
* 4) user callback header files
==================================================================================================*/
#include "Mcal.h"
#include "CDD_Sbc_fs26_VS_0_PBcfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SBC_FS26_VENDOR_ID_CFG_H                    43
#define SBC_FS26_MODULE_ID_CFG_H                    255
#define SBC_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H     4
#define SBC_FS26_AR_RELEASE_MINOR_VERSION_CFG_H     7
#define SBC_FS26_AR_RELEASE_REVISION_VERSION_CFG_H  0
#define SBC_FS26_SW_MAJOR_VERSION_CFG_H             2
#define SBC_FS26_SW_MINOR_VERSION_CFG_H             0
#define SBC_FS26_SW_PATCH_VERSION_CFG_H             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    /* Check if current file and Mcal header file are of the same Autosar version */
    #if ((SBC_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (SBC_FS26_AR_RELEASE_MINOR_VERSION_CFG_H != MCAL_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of CDD_Sbc_fs26_Cfg.h and Mcal.h are different"
    #endif
#endif

/* Check if CDD_Sbc_fs26_VS_0_PBcfg header file and Sbc_fs26 configuration header file are of the same vendor */
#if (SBC_FS26_VENDOR_ID_VS_0_PBCFG_H != SBC_FS26_VENDOR_ID_CFG_H)
    #error "CDD_Sbc_fs26_VS_0_PBcfg.h and CDD_Sbc_fs26_Cfg.h have different vendor IDs"
#endif
/* Check if CDD_Sbc_fs26_VS_0_PBcfg header file and Sbc_fs26 configuration header file are of the same module */
#if (SBC_FS26_MODULE_ID_VS_0_PBCFG_H != SBC_FS26_MODULE_ID_CFG_H)
    #error "CDD_Sbc_fs26_VS_0_PBcfg.h and CDD_Sbc_fs26_Cfg.h have different module IDs"
#endif
/* Check if CDD_Sbc_fs26_VS_0_PBcfg header file and Sbc_fs26 configuration header file are of the same Autosar version */
#if ((SBC_FS26_AR_RELEASE_MAJOR_VERSION_VS_0_PBCFG_H != SBC_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (SBC_FS26_AR_RELEASE_MINOR_VERSION_VS_0_PBCFG_H != SBC_FS26_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (SBC_FS26_AR_RELEASE_REVISION_VERSION_VS_0_PBCFG_H != SBC_FS26_AR_RELEASE_REVISION_VERSION_CFG_H))
    #error "AutoSar Version Numbers of CDD_Sbc_fs26_VS_0_PBcfg.h and CDD_Sbc_fs26_Cfg.h are different"
#endif
/* Check if CDD_Sbc_fs26_VS_0_PBcfg header file and Sbc_fs26 configuration header file are of the same software version */
#if ((SBC_FS26_SW_MAJOR_VERSION_VS_0_PBCFG_H != SBC_FS26_SW_MAJOR_VERSION_CFG_H) || \
     (SBC_FS26_SW_MINOR_VERSION_VS_0_PBCFG_H != SBC_FS26_SW_MINOR_VERSION_CFG_H) || \
     (SBC_FS26_SW_PATCH_VERSION_VS_0_PBCFG_H != SBC_FS26_SW_PATCH_VERSION_CFG_H))
    #error "Software Version Numbers of CDD_Sbc_fs26_VS_0_PBcfg.h and CDD_Sbc_fs26_Cfg.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/**
* @brief   Switches the Development Error functionality ON or OFF.
* @details Switches the Development Error Detection and Notification ON or OFF.
*/
#define SBC_FS26_DEV_ERROR_DETECT           (STD_OFF)

/**
* @brief Switch to globaly enable/disable the production error reporting.
*/
#define SBC_FS26_DISABLE_DEM_ERROR_REPORT    (STD_ON)

/**
* @brief   Switches the Version Information API functionality ON or OFF.
* @details Switches the Sbc_fs26_GetVersionInfo function ON or OFF.
*/
#define SBC_FS26_VERSION_INFO_API           (STD_OFF)

/**
* @brief   Switches the Sbc_fs26_SetWakeup and Sbc_fs26_GetWakeup functions ON or OFF.
*/
#define SBC_FS26_WAKEUP_API           (STD_ON)
//yjcheon 11_21
/**
* @brief   Switches the Sbc_fs26_SetLDT and Sbc_fs26_GetLDTValue functions ON or OFF.
*/
#define SBC_FS26_LDT_FUNCTION_API           (STD_OFF)

/**
* @brief   Switches the Sbc_fs26_SetAmux function ON or OFF.
*/
#define SBC_FS26_AMUX_CHANNEL_API           (STD_OFF)

/**
* @brief   Switches the Sbc_fs26_SetRegulatorState function ON or OFF.
*/
#define SBC_FS26_SET_REGULATOR_API           (STD_ON)

/**
* @brief   Switches the Sbc_fs26_PerformAbist2Check function ON or OFF.
*/
#define SBC_FS26_ABIST2_CHECK_API           (STD_OFF)

/**
* @brief   Pre-compile Support.
*/
#define SBC_FS26_PRECOMPILE_SUPPORT         (STD_OFF)

/**
* @brief   External watchdog used.
*/
#define SBC_FS26_EXTERNAL_WDG_USED          (FALSE)


/**
* @brief   Timeout duration. The unit of measurement is given by SbcTimeoutMethod
*/
#define SBC_FS26_TIMEOUT_DURATION      (50000U)

/**
* @brief   OsIf counter type used in timeout
*/
#define SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE           (OSIF_COUNTER_DUMMY)

/**
* @brief   SPI level - synchronous transmit.
*/
#define SBC_FS26_SPI_LEVEL_DELIVERED        (0U)

#define SBC_FS26_SYNC_TRANSMIT

/**
* @brief   User mode support.
*/
#define SBC_FS26_ENABLE_USER_MODE_SUPPORT   (STD_OFF)

/**
* @brief   Sbc_fs26 external configuration
*/
#define SBC_FS26_CONFIG_EXT \
    SBC_FS26_CONFIG_VS_0_PB 
/*==================================================================================================
*                                            ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* CDD_SBC_FS26_CFG_H */

