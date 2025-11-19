/*==================================================================================================
*   Project              : RTD AUTOSAR 4.7 
*   Platform             : CORTEXM
*   Peripheral           : SIUL2
*   Dependencies         : none
*
*   Autosar Version      : 4.7.0
*   Autosar Revision     : ASR_REL_4_7_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 3.0.0
*   Build Version        : S32K3_AUTOSAR_4_4_-_R21-11_RTD_3_0_0_D2303_ASR_REL_4_7_REV_0000_20230331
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

#ifndef SIUL2_PORT_IP_CFG_H
#define SIUL2_PORT_IP_CFG_H

/**
*   @file      Siul2_Port_Ip_Cfg.h
*
*   @addtogroup Port_CFG
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32K324_SIUL2.h"
#include "Siul2_Port_Ip_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SIUL2_PORT_IP_VENDOR_ID_CFG_H                       43
#define SIUL2_PORT_IP_AR_RELEASE_MAJOR_VERSION_CFG_H        4
#define SIUL2_PORT_IP_AR_RELEASE_MINOR_VERSION_CFG_H        7
#define SIUL2_PORT_IP_AR_RELEASE_REVISION_VERSION_CFG_H     0
#define SIUL2_PORT_IP_SW_MAJOR_VERSION_CFG_H                3
#define SIUL2_PORT_IP_SW_MINOR_VERSION_CFG_H                0
#define SIUL2_PORT_IP_SW_PATCH_VERSION_CFG_H                0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if the files Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are of the same version */
#if (SIUL2_PORT_IP_VENDOR_ID_CFG_H != SIUL2_PORT_IP_TYPES_VENDOR_ID_H)
    #error "Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h have different vendor ids"
#endif
/* Check if Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are of the same Autosar version */
#if ((SIUL2_PORT_IP_AR_RELEASE_MAJOR_VERSION_CFG_H    != SIUL2_PORT_IP_TYPES_AR_RELEASE_MAJOR_VERSION_H) || \
     (SIUL2_PORT_IP_AR_RELEASE_MINOR_VERSION_CFG_H    != SIUL2_PORT_IP_TYPES_AR_RELEASE_MINOR_VERSION_H) || \
     (SIUL2_PORT_IP_AR_RELEASE_REVISION_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_AR_RELEASE_REVISION_VERSION_H) \
    )
    #error "AutoSar Version Numbers of Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are different"
#endif
/* Check if Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are of the same Software version */
#if ((SIUL2_PORT_IP_SW_MAJOR_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_SW_MAJOR_VERSION_H) || \
     (SIUL2_PORT_IP_SW_MINOR_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_SW_MINOR_VERSION_H) || \
     (SIUL2_PORT_IP_SW_PATCH_VERSION_CFG_H != SIUL2_PORT_IP_TYPES_SW_PATCH_VERSION_H)    \
    )
    #error "Software Version Numbers of Siul2_Port_Ip_Cfg.h and Siul2_Port_Ip_Types.h are different"
#endif
/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                      DEFINES AND MACROS
==================================================================================================*/
#define SIUL2_MSCR_SSS_MASK                      (0xFU)
#define SIUL2_MSCR_SSS_SHIFT                     (0U)
#define SIUL2_MSCR_SSS_WIDTH                     (4U)
#define SIUL2_MSCR_SSS(x)                        (((uint32)(((uint32)(x)) << SIUL2_MSCR_SSS_SHIFT)) & SIUL2_MSCR_SSS_MASK)

#define SIUL2_MSCR_SRE_MASK                      (0x4000U)
#define SIUL2_MSCR_SRE_SHIFT                     (14U)
#define SIUL2_MSCR_SRE_WIDTH                     (1U)
#define SIUL2_MSCR_SRE(x)                        (((uint32)(((uint32)(x)) << SIUL2_MSCR_SRE_SHIFT)) & SIUL2_MSCR_SRE_MASK)


/*! @brief Definitions for BOARD_InitPins Functional Group */

/*! @brief User number of configured pins */
#define NUM_OF_CONFIGURED_PINS0 52

#define PORT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Port_MemMap.h"

/*! @brief User configuration structure */
extern const Siul2_Port_Ip_PinSettingsConfig g_pin_mux_InitConfigArr0[NUM_OF_CONFIGURED_PINS0];

#define PORT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Port_MemMap.h"
#define SIUL2_MSCR_SSS_MASK                      (0xFU)
#define SIUL2_MSCR_SSS_SHIFT                     (0U)
#define SIUL2_MSCR_SSS_WIDTH                     (4U)
#define SIUL2_MSCR_SSS(x)                        (((uint32)(((uint32)(x)) << SIUL2_MSCR_SSS_SHIFT)) & SIUL2_MSCR_SSS_MASK)

#define SIUL2_MSCR_SRE_MASK                      (0x4000U)
#define SIUL2_MSCR_SRE_SHIFT                     (14U)
#define SIUL2_MSCR_SRE_WIDTH                     (1U)
#define SIUL2_MSCR_SRE(x)                        (((uint32)(((uint32)(x)) << SIUL2_MSCR_SRE_SHIFT)) & SIUL2_MSCR_SRE_MASK)


/*! @brief Definitions for PinsFunc_WB Functional Group */

/*! @brief No pin was configured for this group or no need any configuration */

/*! @brief Defines for user pin and port configurations */
#define CAN0_RX_PIN             6u
#define CAN0_RX_PORT            PTA_L_HALF
#define CAN0_TX_PIN             7u
#define CAN0_TX_PORT            PTA_L_HALF
#define PTC_CURRENT_PIN         15u
#define PTC_CURRENT_PORT        PTB_L_HALF
#define LPSPI0_PCS0_PIN         0u
#define LPSPI0_PCS0_PORT        PTB_L_HALF
#define BMIC_RESET_PIN          13u
#define BMIC_RESET_PORT         PTA_H_HALF
#define RGBLED0_GREEN_PIN       14u
#define RGBLED0_GREEN_PORT      PTA_H_HALF
#define RGBLED0_BLUE_PIN        15u
#define RGBLED0_BLUE_PORT       PTA_H_HALF
#define LPSPI2_PCS0_PIN         9u
#define LPSPI2_PCS0_PORT        PTB_H_HALF
#define LPSPI2_SOUT_PIN         3u
#define LPSPI2_SOUT_PORT        PTB_L_HALF
#define LPSPI2_SIN_PIN          2u
#define LPSPI2_SIN_PORT         PTB_L_HALF
#define LPSPI2_SCK_PIN          13u
#define LPSPI2_SCK_PORT         PTB_H_HALF
#define CAN0_EN_PIN             5u
#define CAN0_EN_PORT            PTC_H_HALF
#define KL30B_ADI_PIN           9u
#define KL30B_ADI_PORT          PTC_H_HALF
#define KL30_ADI_PIN            10u
#define KL30_ADI_PORT           PTC_H_HALF
#define LPSPI0_SOUT_PIN         1u
#define LPSPI0_SOUT_PORT        PTB_L_HALF
#define WAKEUP_FROM_MCU_PIN     10u
#define WAKEUP_FROM_MCU_PORT    PTB_L_HALF
#define LPUART6_TX_PIN          0u
#define LPUART6_TX_PORT         PTA_H_HALF
#define LPUART6_RX_PIN          15u
#define LPUART6_RX_PORT         PTA_L_HALF
#define DG1_2ED2410_PIN         5u
#define DG1_2ED2410_PORT        PTE_H_HALF
#define DG2_2ED2410_PIN         6u
#define DG2_2ED2410_PORT        PTE_H_HALF
#define C_FET_STATUS_PIN        8u
#define C_FET_STATUS_PORT       PTE_H_HALF
#define D_FET_STATUS_PIN        9u
#define D_FET_STATUS_PORT       PTE_H_HALF
#define ADC1_S10_PIN            11u
#define ADC1_S10_PORT           PTA_L_HALF
#define CURRENT_SENSOR_2ED2410_PIN 1u
#define CURRENT_SENSOR_2ED2410_PORT PTE_L_HALF
#define TEMP_SENSOR_2ED2410_PIN 0u
#define TEMP_SENSOR_2ED2410_PORT PTE_L_HALF
#define EN_2ED2410_PIN          10u
#define EN_2ED2410_PORT         PTE_H_HALF
#define BMIC_CS_PIN             3u
#define BMIC_CS_PORT            PTD_L_HALF
#define LPSPI1_SOUT_PIN         2u
#define LPSPI1_SOUT_PORT        PTD_L_HALF
#define LPSPI0_SIN_PIN          9u
#define LPSPI0_SIN_PORT         PTC_L_HALF
#define LPSPI0_SCK_PIN          8u
#define LPSPI0_SCK_PORT         PTC_L_HALF
#define EIS_MCU_POWER_PIN       4u
#define EIS_MCU_POWER_PORT      PTD_H_HALF
#define LPSPI1_SCK_PIN          3u
#define LPSPI1_SCK_PORT         PTA_L_HALF
#define LPSPI1_SIN_PIN          2u
#define LPSPI1_SIN_PORT         PTA_L_HALF
#define EIS_READY_TXBMS_PIN     15u
#define EIS_READY_TXBMS_PORT    PTD_H_HALF
#define EIS_BUSY_TXBMS_PIN      14u
#define EIS_BUSY_TXBMS_PORT     PTD_H_HALF
#define EIS_SUCCESS_TXBMS_PIN   13u
#define EIS_SUCCESS_TXBMS_PORT  PTD_H_HALF
#define EIS_EMG_RXBMS_PIN       12u
#define EIS_EMG_RXBMS_PORT      PTD_H_HALF
#define EIS_START_RXBMS_PIN     11u
#define EIS_START_RXBMS_PORT    PTD_H_HALF
#define EIS_STOP_RXBMS_PIN      10u
#define EIS_STOP_RXBMS_PORT     PTD_H_HALF
#define LPUART4_RX_PIN          1u
#define LPUART4_RX_PORT         PTB_H_HALF
#define LPUART4_TX_PIN          0u
#define LPUART4_TX_PORT         PTB_H_HALF
#define WKUP_Test_PIN           13u
#define WKUP_Test_PORT          PTA_L_HALF
#define CAN0_STB_PIN            4u
#define CAN0_STB_PORT           PTC_H_HALF
#define CAN_ERRN_PIN            7u
#define CAN_ERRN_PORT           PTC_H_HALF
#define INT_2ED2410_PIN         14u
#define INT_2ED2410_PORT        PTA_L_HALF
#define C_FET_SET_PIN           7u
#define C_FET_SET_PORT          PTE_H_HALF
#define D_FET_SET_PIN           12u
#define D_FET_SET_PORT          PTA_L_HALF
#define IGN_Status_PIN          15u
#define IGN_Status_PORT         PTC_H_HALF
#define BMIC_WKUP_PIN           12u
#define BMIC_WKUP_PORT          PTA_H_HALF
#define PTC_EN_PIN              11u
#define PTC_EN_PORT             PTB_L_HALF
#define PTC_PWM_R2_PIN          5u
#define PTC_PWM_R2_PORT         PTD_L_HALF
#define BMIC_Fault_PIN          0u
#define BMIC_Fault_PORT         PTD_L_HALF

/*==================================================================================================
                                           ENUMS
==================================================================================================*/

/*==================================================================================================
                               STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                               GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                               FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* SIUL2_PORT_IP_CFG_H */

