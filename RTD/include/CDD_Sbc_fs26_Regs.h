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

/**
* @file         CDD_Sbc_fs26_Regs.h
* @version      2.0.0
*
* @brief        AUTOSAR Sbc_fs26 - module generic types file.
* @details      Contains generic FS26 driver types and structures.
*
* @addtogroup   CDD_SBC_FS26_DRIVER
* @{
*/

#ifndef CDD_SBC_FS26_REGS_H
#define CDD_SBC_FS26_REGS_H

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SBC_FS26_REG_VENDOR_ID                    43
#define SBC_FS26_REG_MODULE_ID                    255
#define SBC_FS26_REG_AR_RELEASE_MAJOR_VERSION     4
#define SBC_FS26_REG_AR_RELEASE_MINOR_VERSION     7
#define SBC_FS26_REG_AR_RELEASE_REVISION_VERSION  0
#define SBC_FS26_REG_SW_MAJOR_VERSION             2
#define SBC_FS26_REG_SW_MINOR_VERSION             0
#define SBC_FS26_REG_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/******************************************************************************/
/* M_DEVICEID - Type: R                                                       */
/******************************************************************************/

#define SBC_FS26_M_DEVICEID_ADDR             ((uint8)0x00U)
#define SBC_FS26_M_DEVICEID_DEFAULT          ((uint16)0x01C0U)

/* Device ID */
#define SBC_FS26_M_DEV_ID_MASK               ((uint16)0x003FU)
#define SBC_FS26_M_DEV_ID_SHIFT              ((uint16)0x0000U)
/* Device Family Identification */
#define SBC_FS26_M_FAM_ID_MASK               ((uint16)0x03C0U)
#define SBC_FS26_M_FAM_ID_SHIFT              ((uint16)0x0006U)
/* Metal Mask revision */
#define SBC_FS26_M_METAL_LAYER_REV_MASK      ((uint16)0x1C00U)
#define SBC_FS26_M_METAL_LAYER_REV_SHIFT     ((uint16)0x0010U)
/* Full Layer Mask revision */
#define SBC_FS26_M_FULL_LAYER_REV_MASK       ((uint16)0xE000U)
#define SBC_FS26_M_FULL_LAYER_REV_SHIFT      ((uint16)0x0013U)

/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_0              (((uint16)0x0000U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_1              (((uint16)0x0001U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_2              (((uint16)0x0002U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_3              (((uint16)0x0003U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_4              (((uint16)0x0004U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_5              (((uint16)0x0005U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_6              (((uint16)0x0006U) << SBC_FS26_M_FAM_ID_SHIFT)
/* FS26 family */
#define SBC_FS26_M_FAM_ID_FS26               (((uint16)0x0007U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_8              (((uint16)0x0008U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_9              (((uint16)0x0009U) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_10             (((uint16)0x000AU) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_11             (((uint16)0x000BU) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_12             (((uint16)0x000CU) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_13             (((uint16)0x000DU) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_14             (((uint16)0x000EU) << SBC_FS26_M_FAM_ID_SHIFT)
/* Reserved */
#define SBC_FS26_M_FAM_ID_RES_15             (((uint16)0x000FU) << SBC_FS26_M_FAM_ID_SHIFT)

/* Rev X.0 ( Default full Layer revision) */
#define SBC_FS26_M_METAL_LAYER_REV_0         (((uint16)0x0000U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)
/* Rev X.1 */
#define SBC_FS26_M_METAL_LAYER_REV_1         (((uint16)0x0001U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)
/* Rev X.2 */
#define SBC_FS26_M_METAL_LAYER_REV_2         (((uint16)0x0002U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)
/* Rev X.3 */
#define SBC_FS26_M_METAL_LAYER_REV_3         (((uint16)0x0003U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)
/* Rev X.4 */
#define SBC_FS26_M_METAL_LAYER_REV_4         (((uint16)0x0004U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)
/* Rev X.5 */
#define SBC_FS26_M_METAL_LAYER_REV_5         (((uint16)0x0005U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)
/* Rev X.6 */
#define SBC_FS26_M_METAL_LAYER_REV_6         (((uint16)0x0006U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)
/* Rev X.7 */
#define SBC_FS26_M_METAL_LAYER_REV_7         (((uint16)0x0007U) << SBC_FS26_M_METAL_LAYER_REV_SHIFT)

/* Unused */
#define SBC_FS26_M_FULL_LAYER_REV_UNUSED     (((uint16)0x0000U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)
/* Pass A silicon */
#define SBC_FS26_M_FULL_LAYER_REV_A          (((uint16)0x0001U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)
/* Pass B silicon */
#define SBC_FS26_M_FULL_LAYER_REV_B          (((uint16)0x0002U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)
/* Pass C silicon */
#define SBC_FS26_M_FULL_LAYER_REV_C          (((uint16)0x0003U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)
/* Pass D silicon */
#define SBC_FS26_M_FULL_LAYER_REV_D          (((uint16)0x0004U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)
/* Pass E silicon */
#define SBC_FS26_M_FULL_LAYER_REV_E          (((uint16)0x0005U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)
/* Pass F silicon */
#define SBC_FS26_M_FULL_LAYER_REV_F          (((uint16)0x0006U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)
/* Pass G silicon */
#define SBC_FS26_M_FULL_LAYER_REV_G          (((uint16)0x0007U) << SBC_FS26_M_FULL_LAYER_REV_SHIFT)

/******************************************************************************/
/* M_PROGID - Type: R                                                         */
/******************************************************************************/

#define SBC_FS26_M_PROGID_ADDR               ((uint8)0x01U)
#define SBC_FS26_M_PROGID_DEFAULT            ((uint16)0x00C0U)

/* Lower byte to set the second letter for OTP ID code (A-Z) */
#define SBC_FS26_M_PROG_IDL_MASK             ((uint16)0x00FFU)
#define SBC_FS26_M_PROG_IDL_SHIFT            ((uint16)0x0000U)
/* Higher byte to set the first letter for the OTP ID code (A-Z) */
#define SBC_FS26_M_PROG_IDH_MASK             ((uint16)0xFF00U)
#define SBC_FS26_M_PROG_IDH_SHIFT            ((uint16)0x0008U)

/******************************************************************************/
/* M_STATUS - Type: R                                                         */
/******************************************************************************/

#define SBC_FS26_M_STATUS_ADDR               ((uint8)0x02U)
#define SBC_FS26_M_STATUS_DEFAULT            ((uint16)0x0000U)

/* Real time Status of LDO1 Regulator */
#define SBC_FS26_M_LDO1_S_MASK               ((uint16)0x0001U)
#define SBC_FS26_M_LDO1_S_SHIFT              ((uint16)0x0000U)
/* Real time status of LDO2 Regulator */
#define SBC_FS26_M_LDO2_S_MASK               ((uint16)0x0002U)
#define SBC_FS26_M_LDO2_S_SHIFT              ((uint16)0x0001U)
/* Real time status of VCORE Regulator */
#define SBC_FS26_M_CORE_S_MASK               ((uint16)0x0004U)
#define SBC_FS26_M_CORE_S_SHIFT              ((uint16)0x0002U)
/* Real time status of TRK1 Regulator */
#define SBC_FS26_M_TRK1_S_MASK               ((uint16)0x0008U)
#define SBC_FS26_M_TRK1_S_SHIFT              ((uint16)0x0003U)
/* Real time status of TRK2 Regulator */
#define SBC_FS26_M_TRK2_S_MASK               ((uint16)0x0010U)
#define SBC_FS26_M_TRK2_S_SHIFT              ((uint16)0x0004U)
/* Real time status of VPRE Regulator */
#define SBC_FS26_M_VPRE_S_MASK               ((uint16)0x0020U)
#define SBC_FS26_M_VPRE_S_SHIFT              ((uint16)0x0005U)
/* Real time status of VBST Regulator */
#define SBC_FS26_M_VBST_S_MASK               ((uint16)0x0040U)
#define SBC_FS26_M_VBST_S_SHIFT              ((uint16)0x0006U)
/* Real time status of VREF Regulator */
#define SBC_FS26_M_VREF_S_MASK               ((uint16)0x0080U)
#define SBC_FS26_M_VREF_S_SHIFT              ((uint16)0x0007U)
/* GPIO1 pin status */
#define SBC_FS26_M_GPIO1_S_MASK              ((uint16)0x0100U)
#define SBC_FS26_M_GPIO1_S_SHIFT             ((uint16)0x0008U)
/* GPIO2 pin status */
#define SBC_FS26_M_GPIO2_S_MASK              ((uint16)0x0200U)
#define SBC_FS26_M_GPIO2_S_SHIFT             ((uint16)0x0009U)
/* Real time status of WAKE1 pin */
#define SBC_FS26_M_WK1_S_MASK                ((uint16)0x0400U)
#define SBC_FS26_M_WK1_S_SHIFT               ((uint16)0x000AU)
/* Real time status of WAKE2 pin */
#define SBC_FS26_M_WK2_S_MASK                ((uint16)0x0800U)
#define SBC_FS26_M_WK2_S_SHIFT               ((uint16)0x000BU)
/* Real time status of VBST FB pin */
#define SBC_FS26_M_VBSTFB_UV_S_MASK          ((uint16)0x1000U)
#define SBC_FS26_M_VBSTFB_UV_S_SHIFT         ((uint16)0x000CU)
/* Real time status of VBST switching status */
#define SBC_FS26_M_VBSTFB_ACTIVE_S_MASK      ((uint16)0x2000U)
#define SBC_FS26_M_VBSTFB_ACTIVE_S_SHIFT     ((uint16)0x000DU)
/* Real time status of MCU FLASH MODE */
#define SBC_FS26_M_VDBG_VOLT_S_MASK          ((uint16)0x4000U)
#define SBC_FS26_M_VDBG_VOLT_S_SHIFT         ((uint16)0x000EU)
/* Real time status of Thermal Warning flag */
#define SBC_FS26_M_TWARN_S_MASK              ((uint16)0x8000U)
#define SBC_FS26_M_TWARN_S_SHIFT             ((uint16)0x000FU)

/* LDO1 is Disabled */
#define SBC_FS26_M_LDO1_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_LDO1_S_SHIFT)
/* LDO1 is Enabled */
#define SBC_FS26_M_LDO1_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_LDO1_S_SHIFT)

/* LDO2 is Disabled */
#define SBC_FS26_M_LDO2_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_LDO2_S_SHIFT)
/* LDO2 is Enabled */
#define SBC_FS26_M_LDO2_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_LDO2_S_SHIFT)

/* VCORE is Disabled */
#define SBC_FS26_M_CORE_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_CORE_S_SHIFT)
/* VCORE is Enabled */
#define SBC_FS26_M_CORE_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_CORE_S_SHIFT)

/* TRK1 is Disabled */
#define SBC_FS26_M_TRK1_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_TRK1_S_SHIFT)
/* TRK1 is Enabled */
#define SBC_FS26_M_TRK1_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_TRK1_S_SHIFT)

/* TRK2 is Disabled */
#define SBC_FS26_M_TRK2_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_TRK2_S_SHIFT)
/* TRK2 is Enabled */
#define SBC_FS26_M_TRK2_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_TRK2_S_SHIFT)

/* VPRE is Disabled */
#define SBC_FS26_M_VPRE_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_VPRE_S_SHIFT)
/* VPRE is Enabled */
#define SBC_FS26_M_VPRE_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_VPRE_S_SHIFT)

/* VBST is Disabled or not switching (Pass through mode) */
#define SBC_FS26_M_VBST_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_VBST_S_SHIFT)
/* VBST is Enabled */
#define SBC_FS26_M_VBST_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_VBST_S_SHIFT)

/* VREF is Disabled */
#define SBC_FS26_M_VREF_S_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_VREF_S_SHIFT)
/* VREF is Enabled */
#define SBC_FS26_M_VREF_S_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_VREF_S_SHIFT)

/* GPIO1 is low */
#define SBC_FS26_M_GPIO1_S_LOW               (((uint16)0x0000U) << SBC_FS26_M_GPIO1_S_SHIFT)
/* GPIO1 is high */
#define SBC_FS26_M_GPIO1_S_HIGH              (((uint16)0x0001U) << SBC_FS26_M_GPIO1_S_SHIFT)

/* GPIO2 is low */
#define SBC_FS26_M_GPIO2_S_LOW               (((uint16)0x0000U) << SBC_FS26_M_GPIO2_S_SHIFT)
/* GPIO2 is high */
#define SBC_FS26_M_GPIO2_S_HIGH              (((uint16)0x0001U) << SBC_FS26_M_GPIO2_S_SHIFT)

/* WAKE1 is low */
#define SBC_FS26_M_WK1_S_LOW                 (((uint16)0x0000U) << SBC_FS26_M_WK1_S_SHIFT)
/* WAKE1 is high */
#define SBC_FS26_M_WK1_S_HIGH                (((uint16)0x0001U) << SBC_FS26_M_WK1_S_SHIFT)

/* WAKE2 is low */
#define SBC_FS26_M_WK2_S_LOW                 (((uint16)0x0000U) << SBC_FS26_M_WK2_S_SHIFT)
/* WAKE2 is high */
#define SBC_FS26_M_WK2_S_HIGH                (((uint16)0x0001U) << SBC_FS26_M_WK2_S_SHIFT)

/* VSBT_FB below VBST_UV_TH */
#define SBC_FS26_M_VBSTFB_UV_S_BELOW         (((uint16)0x0000U) << SBC_FS26_M_VBSTFB_UV_S_SHIFT)
/* VSBT_FB above VBST_UV_TH */
#define SBC_FS26_M_VBSTFB_UV_S_ABOVE         (((uint16)0x0001U) << SBC_FS26_M_VBSTFB_UV_S_SHIFT)

/* VBST LX node is not switching */
#define SBC_FS26_M_VBSTFB_ACTIVE_S_BELOW     (((uint16)0x0000U) << SBC_FS26_M_VBSTFB_ACTIVE_S_SHIFT)
/* VBST LX node is switching */
#define SBC_FS26_M_VBSTFB_ACTIVE_S_ABOVE     (((uint16)0x0001U) << SBC_FS26_M_VBSTFB_ACTIVE_S_SHIFT)

/* Debug pin voltage below VNORM_MAX (1.8V) */
#define SBC_FS26_M_VDBG_VOLT_S_BELOW         (((uint16)0x0000U) << SBC_FS26_M_VDBG_VOLT_S_SHIFT)
/* Debug pin voltage above VDBG_MIN (2.4 V) */
#define SBC_FS26_M_VDBG_VOLT_S_ABOVE         (((uint16)0x0001U) << SBC_FS26_M_VDBG_VOLT_S_SHIFT)

/* TJ is below TWARN threshold */
#define SBC_FS26_M_TWARN_S_BELOW             (((uint16)0x0000U) << SBC_FS26_M_TWARN_S_SHIFT)
/* TJ is above TWARN threshold */
#define SBC_FS26_M_TWARN_S_ABOVE             (((uint16)0x0001U) << SBC_FS26_M_TWARN_S_SHIFT)

/******************************************************************************/
/* M_TSD_FLG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_TSD_FLG_ADDR              ((uint8)0x03U)
#define SBC_FS26_M_TSD_FLG_DEFAULT           ((uint16)0x0000U)

/* Interrupt flag when LDO1 Thermal shutdown event occurs */
#define SBC_FS26_M_LDO1TSD_I_MASK            ((uint16)0x0001U)
#define SBC_FS26_M_LDO1TSD_I_SHIFT           ((uint16)0x0000U)
/* Interrupt flag when LDO2 Thermal shutdown event occurs */
#define SBC_FS26_M_LDO2TSD_I_MASK            ((uint16)0x0002U)
#define SBC_FS26_M_LDO2TSD_I_SHIFT           ((uint16)0x0001U)
/* Interrupt flag when VCORE Thermal shutdown event occurs */
#define SBC_FS26_M_CORETSD_I_MASK            ((uint16)0x0004U)
#define SBC_FS26_M_CORETSD_I_SHIFT           ((uint16)0x0002U)
/* Interrupt flag when TRK1 Thermal shutdown event occurs */
#define SBC_FS26_M_TRK1TSD_I_MASK            ((uint16)0x0008U)
#define SBC_FS26_M_TRK1TSD_I_SHIFT           ((uint16)0x0003U)
/* Interrupt flag when TRK2 Thermal shutdown event occurs */
#define SBC_FS26_M_TRK2TSD_I_MASK            ((uint16)0x0010U)
#define SBC_FS26_M_TRK2TSD_I_SHIFT           ((uint16)0x0004U)
/* Interrupt flag when VPRE Thermal shutdown event occurs */
#define SBC_FS26_M_VPRETSD_I_MASK            ((uint16)0x0020U)
#define SBC_FS26_M_VPRETSD_I_SHIFT           ((uint16)0x0005U)
/* Interrupt flag when GPIO1 Thermal shutdown event occurs */
#define SBC_FS26_M_GPIO1TSD_I_MASK           ((uint16)0x0040U)
#define SBC_FS26_M_GPIO1TSD_I_SHIFT          ((uint16)0x0006U)
/* Central Temp sensor has crossed the Thermal warning threshold on the rising edge */
#define SBC_FS26_M_TWARN_I_MASK              ((uint16)0x8000U)
#define SBC_FS26_M_TWARN_I_SHIFT             ((uint16)0x000FU)

/* No Thermal Shutdown event detected */
#define SBC_FS26_M_LDO1TSD_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_LDO1TSD_I_SHIFT)
/* Thermal Shutdown event occurred */
#define SBC_FS26_M_LDO1TSD_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_LDO1TSD_I_SHIFT)

/* No Thermal Shutdown event detected */
#define SBC_FS26_M_LDO2TSD_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_LDO2TSD_I_SHIFT)
/* Thermal Shutdown event occurred */
#define SBC_FS26_M_LDO2TSD_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_LDO2TSD_I_SHIFT)

/* No Thermal Shutdown event detected */
#define SBC_FS26_M_CORETSD_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_CORETSD_I_SHIFT)
/* Thermal Shutdown event occurred */
#define SBC_FS26_M_CORETSD_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_CORETSD_I_SHIFT)

/* No Thermal Shutdown event detected */
#define SBC_FS26_M_TRK1TSD_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_TRK1TSD_I_SHIFT)
/* Thermal Shutdown event occurred */
#define SBC_FS26_M_TRK1TSD_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_TRK1TSD_I_SHIFT)

/* No Thermal Shutdown event detected */
#define SBC_FS26_M_TRK2TSD_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_TRK2TSD_I_SHIFT)
/* Thermal Shutdown event occurred */
#define SBC_FS26_M_TRK2TSD_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_TRK2TSD_I_SHIFT)

/* No Thermal Shutdown event detected */
#define SBC_FS26_M_VPRETSD_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_VPRETSD_I_SHIFT)
/* Thermal Shutdown event occurred */
#define SBC_FS26_M_VPRETSD_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_VPRETSD_I_SHIFT)

/* No Thermal Shutdown event detected */
#define SBC_FS26_M_GPIO1TSD_I_NO_EVENT       (((uint16)0x0000U) << SBC_FS26_M_GPIO1TSD_I_SHIFT)
/* Thermal Shutdown event occurred */
#define SBC_FS26_M_GPIO1TSD_I_EVENT          (((uint16)0x0001U) << SBC_FS26_M_GPIO1TSD_I_SHIFT)

/* No Thermal warning detected */
#define SBC_FS26_M_TWARN_I_NO_WARNING        (((uint16)0x0000U) << SBC_FS26_M_TWARN_I_SHIFT)
/* Thermal warning occurred */
#define SBC_FS26_M_TWARN_I_WARNING           (((uint16)0x0001U) << SBC_FS26_M_TWARN_I_SHIFT)

/******************************************************************************/
/* M_TSD_MSK - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_TSD_MSK_ADDR              ((uint8)0x04U)
#define SBC_FS26_M_TSD_MSK_DEFAULT           ((uint16)0x0000U)

/* Inhibit Interrupt when LDO1 Thermal Shutdown occurs */
#define SBC_FS26_M_LDO1TSD_M_MASK            ((uint16)0x0001U)
#define SBC_FS26_M_LDO1TSD_M_SHIFT           ((uint16)0x0000U)
/* Inhibit Interrupt when LDO2 Thermal Shutdown occurs */
#define SBC_FS26_M_LDO2TSD_M_MASK            ((uint16)0x0002U)
#define SBC_FS26_M_LDO2TSD_M_SHIFT           ((uint16)0x0001U)
/* Inhibit Interrupt when VCORE Thermal Shutdown occurs */
#define SBC_FS26_M_CORETSD_M_MASK            ((uint16)0x0004U)
#define SBC_FS26_M_CORETSD_M_SHIFT           ((uint16)0x0002U)
/* Inhibit Interrupt when TRK1 Thermal Shutdown occurs */
#define SBC_FS26_M_TRK1TSD_M_MASK            ((uint16)0x0008U)
#define SBC_FS26_M_TRK1TSD_M_SHIFT           ((uint16)0x0003U)
/* Inhibit Interrupt when TRK2 Thermal Shutdown occurs */
#define SBC_FS26_M_TRK2TSD_M_MASK            ((uint16)0x0010U)
#define SBC_FS26_M_TRK2TSD_M_SHIFT           ((uint16)0x0004U)
/* Inhibit Interrupt when VPRE Thermal Shutdown occurs */
#define SBC_FS26_M_VPRETSD_M_MASK            ((uint16)0x0020U)
#define SBC_FS26_M_VPRETSD_M_SHIFT           ((uint16)0x0005U)
/* Inhibit Interrupt when GPIO1 Thermal Shutdown occurs */
#define SBC_FS26_M_GPIO1TSD_M_MASK           ((uint16)0x0040U)
#define SBC_FS26_M_GPIO1TSD_M_SHIFT          ((uint16)0x0006U)
/* Inhibit Interrupt when a Thermal warning occurs */
#define SBC_FS26_M_TWARN_M_MASK              ((uint16)0x8000U)
#define SBC_FS26_M_TWARN_M_SHIFT             ((uint16)0x000FU)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_LDO1TSD_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_LDO1TSD_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_LDO1TSD_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_LDO1TSD_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_LDO2TSD_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_LDO2TSD_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_LDO2TSD_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_LDO2TSD_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_CORETSD_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_CORETSD_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_CORETSD_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_CORETSD_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_TRK1TSD_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_TRK1TSD_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_TRK1TSD_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_TRK1TSD_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_TRK2TSD_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_TRK2TSD_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_TRK2TSD_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_TRK2TSD_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VPRETSD_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_VPRETSD_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VPRETSD_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_VPRETSD_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_GPIO1TSD_M_NOT_MASKED     (((uint16)0x0000U) << SBC_FS26_M_GPIO1TSD_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_GPIO1TSD_M_MASKED         (((uint16)0x0001U) << SBC_FS26_M_GPIO1TSD_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_TWARN_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_M_TWARN_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_TWARN_M_MASKED            (((uint16)0x0001U) << SBC_FS26_M_TWARN_M_SHIFT)

/******************************************************************************/
/* M_REG_FLG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_REG_FLG_ADDR              ((uint8)0x05U)
#define SBC_FS26_M_REG_FLG_DEFAULT           ((uint16)0x0000U)

/* Interrupt flag when LDO1 Over Current event occurs */
#define SBC_FS26_M_LDO1OC_I_MASK             ((uint16)0x0001U)
#define SBC_FS26_M_LDO1OC_I_SHIFT            ((uint16)0x0000U)
/* Interrupt flag when LDO2 Over Current event occurs */
#define SBC_FS26_M_LDO2OC_I_MASK             ((uint16)0x0002U)
#define SBC_FS26_M_LDO2OC_I_SHIFT            ((uint16)0x0001U)
/* Interrupt flag when VCORE Over Current event occurs */
#define SBC_FS26_M_COREOC_I_MASK             ((uint16)0x0004U)
#define SBC_FS26_M_COREOC_I_SHIFT            ((uint16)0x0002U)
/* Interrupt flag when TRK1 Over Current event occurs */
#define SBC_FS26_M_TRK1OC_I_MASK             ((uint16)0x0008U)
#define SBC_FS26_M_TRK1OC_I_SHIFT            ((uint16)0x0003U)
/* Interrupt flag when TRK2 Over Current event occurs */
#define SBC_FS26_M_TRK2OC_I_MASK             ((uint16)0x0010U)
#define SBC_FS26_M_TRK2OC_I_SHIFT            ((uint16)0x0004U)
/* Interrupt flag when VPRE Over Current event occurs */
#define SBC_FS26_M_VPREOC_I_MASK             ((uint16)0x0020U)
#define SBC_FS26_M_VPREOC_I_SHIFT            ((uint16)0x0005U)
/* Interrupt flag when VBST Over Current event occurs */
#define SBC_FS26_M_VBSTOC_I_MASK             ((uint16)0x0040U)
#define SBC_FS26_M_VBSTOC_I_SHIFT            ((uint16)0x0006U)
/* Interrupt flag when VPRE crosses it UVH threshold on the falling edge */
#define SBC_FS26_M_VPREUVH_I_MASK            ((uint16)0x0080U)
#define SBC_FS26_M_VPREUVH_I_SHIFT           ((uint16)0x0007U)
/* Interrupt flag when VBST_FB has crossed Over Voltage Threshold */
#define SBC_FS26_M_VBSTOV_I_MASK             ((uint16)0x0100U)
#define SBC_FS26_M_VBSTOV_I_SHIFT            ((uint16)0x0008U)

/* No Over current event detected */
#define SBC_FS26_M_LDO1OC_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_LDO1OC_I_SHIFT)
/* Over current event occurred */
#define SBC_FS26_M_LDO1OC_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_LDO1OC_I_SHIFT)

/* No Over current event detected */
#define SBC_FS26_M_LDO2OC_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_LDO2OC_I_SHIFT)
/* Over current event occurred */
#define SBC_FS26_M_LDO2OC_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_LDO2OC_I_SHIFT)

/* No Over current event detected */
#define SBC_FS26_M_COREOC_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_COREOC_I_SHIFT)
/* Over current event occurred */
#define SBC_FS26_M_COREOC_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_COREOC_I_SHIFT)

/* No Over current event detected */
#define SBC_FS26_M_TRK1OC_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_TRK1OC_I_SHIFT)
/* Over current event occurred */
#define SBC_FS26_M_TRK1OC_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_TRK1OC_I_SHIFT)

/* No Over current event detected */
#define SBC_FS26_M_TRK2OC_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_TRK2OC_I_SHIFT)
/* Over current event occurred */
#define SBC_FS26_M_TRK2OC_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_TRK2OC_I_SHIFT)

/* No Over current event detected */
#define SBC_FS26_M_VPREOC_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_VPREOC_I_SHIFT)
/* Over current event occurred */
#define SBC_FS26_M_VPREOC_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_VPREOC_I_SHIFT)

/* No Over current event detected */
#define SBC_FS26_M_VBSTOC_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_VBSTOC_I_SHIFT)
/* Over current event occurred */
#define SBC_FS26_M_VBSTOC_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_VBSTOC_I_SHIFT)

/* VPRE has not cross VPRE_UVH threshold */
#define SBC_FS26_M_VPREUVH_I_NOT_CROSSED     (((uint16)0x0000U) << SBC_FS26_M_VPREUVH_I_SHIFT)
/* VPRE crossed VPRE_UVH threshold */
#define SBC_FS26_M_VPREUVH_I_CROSSED         (((uint16)0x0001U) << SBC_FS26_M_VPREUVH_I_SHIFT)

/* VBST has not cross VBST_OV_TH threshold */
#define SBC_FS26_M_VBSTOV_I_NOT_CROSSED      (((uint16)0x0000U) << SBC_FS26_M_VBSTOV_I_SHIFT)
/* VBST crossed VBST_OV_TH threshold */
#define SBC_FS26_M_VBSTOV_I_CROSSED          (((uint16)0x0001U) << SBC_FS26_M_VBSTOV_I_SHIFT)

/******************************************************************************/
/* M_REG_MSK - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_REG_MSK_ADDR              ((uint8)0x06U)
#define SBC_FS26_M_REG_MSK_DEFAULT           ((uint16)0x0000U)

/* Inhibit Interrupt when LDO1 Over Current event occurs */
#define SBC_FS26_M_LDO1OC_M_MASK             ((uint16)0x0001U)
#define SBC_FS26_M_LDO1OC_M_SHIFT            ((uint16)0x0000U)
/* Inhibit Interrupt when LDO2 Over Current event occurs */
#define SBC_FS26_M_LDO2OC_M_MASK             ((uint16)0x0002U)
#define SBC_FS26_M_LDO2OC_M_SHIFT            ((uint16)0x0001U)
/* Inhibit Interrupt when VCORE Over Current event occurs */
#define SBC_FS26_M_COREOC_M_MASK             ((uint16)0x0004U)
#define SBC_FS26_M_COREOC_M_SHIFT            ((uint16)0x0002U)
/* Inhibit Interrupt when TRK1 Over Current event occurs */
#define SBC_FS26_M_TRK1OC_M_MASK             ((uint16)0x0008U)
#define SBC_FS26_M_TRK1OC_M_SHIFT            ((uint16)0x0003U)
/* Inhibit Interrupt when TRK2 Over Current event occurs */
#define SBC_FS26_M_TRK2OC_M_MASK             ((uint16)0x0010U)
#define SBC_FS26_M_TRK2OC_M_SHIFT            ((uint16)0x0004U)
/* Inhibit Interrupt when VPRE Over Current event occurs */
#define SBC_FS26_M_VPREOC_M_MASK             ((uint16)0x0020U)
#define SBC_FS26_M_VPREOC_M_SHIFT            ((uint16)0x0005U)
/* Inhibit Interrupt when VBST Over Current event occurs */
#define SBC_FS26_M_VBSTOC_M_MASK             ((uint16)0x0040U)
#define SBC_FS26_M_VBSTOC_M_SHIFT            ((uint16)0x0006U)
/* Inhibit Interrupt when VPRE Under Voltage event occurs */
#define SBC_FS26_M_VPREUVH_M_MASK            ((uint16)0x0080U)
#define SBC_FS26_M_VPREUVH_M_SHIFT           ((uint16)0x0007U)
/* Inhibit Interrupt when VBST Over Voltage event occurs */
#define SBC_FS26_M_VBSTOV_M_MASK             ((uint16)0x0100U)
#define SBC_FS26_M_VBSTOV_M_SHIFT            ((uint16)0x0008U)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_LDO1OC_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_LDO1OC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_LDO1OC_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_LDO1OC_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_LDO2OC_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_LDO2OC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_LDO2OC_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_LDO2OC_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_COREOC_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_COREOC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_COREOC_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_COREOC_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_TRK1OC_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_TRK1OC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_TRK1OC_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_TRK1OC_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_TRK2OC_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_TRK2OC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_TRK2OC_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_TRK2OC_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VPREOC_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_VPREOC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VPREOC_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_VPREOC_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VBSTOC_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_VBSTOC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VBSTOC_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_VBSTOC_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VPREUVH_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_VPREUVH_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VPREUVH_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_VPREUVH_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VBSTOV_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_VBSTOV_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VBSTOV_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_VBSTOV_M_SHIFT)

/******************************************************************************/
/* M_VSUP_FLG - Type: RW                                                      */
/******************************************************************************/

#define SBC_FS26_M_VSUP_FLG_ADDR             ((uint8)0x07U)
#define SBC_FS26_M_VSUP_FLG_DEFAULT          ((uint16)0x0000U)

/* Interrupt flag when VSUP has crossed its UVH threshold on the falling edge */
#define SBC_FS26_M_VSUPUVH_I_MASK            ((uint16)0x0001U)
#define SBC_FS26_M_VSUPUVH_I_SHIFT           ((uint16)0x0000U)
/* Interrupt flag when VSUP has crossed its UV6 threshold on the falling edge */
#define SBC_FS26_M_VSUPUV6_I_MASK            ((uint16)0x0002U)
#define SBC_FS26_M_VSUPUV6_I_SHIFT           ((uint16)0x0001U)
/* Interrupt flag when VSUP has crossed its OV threshold on the rising edge */
#define SBC_FS26_M_VSUPOV_I_MASK             ((uint16)0x0004U)
#define SBC_FS26_M_VSUPOV_I_SHIFT            ((uint16)0x0002U)
/* Interrupt flag when VBOS has crossed its UVH threshold on the falling edge */
#define SBC_FS26_M_VBOSUVH_I_MASK            ((uint16)0x0008U)
#define SBC_FS26_M_VBOSUVH_I_SHIFT           ((uint16)0x0003U)

/* No VSUP UVH event detected */
#define SBC_FS26_M_VSUPUVH_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_VSUPUVH_I_SHIFT)
/* VSUP UVH event occurred */
#define SBC_FS26_M_VSUPUVH_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_VSUPUVH_I_SHIFT)

/* No VSUP UV6 event detected */
#define SBC_FS26_M_VSUPUV6_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_VSUPUV6_I_SHIFT)
/* VSUP UV6 event occurred */
#define SBC_FS26_M_VSUPUV6_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_VSUPUV6_I_SHIFT)

/* No VSUP OV event detected */
#define SBC_FS26_M_VSUPOV_I_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_M_VSUPOV_I_SHIFT)
/* VSUP OV event occurred */
#define SBC_FS26_M_VSUPOV_I_EVENT            (((uint16)0x0001U) << SBC_FS26_M_VSUPOV_I_SHIFT)

/* No VBOS UVH event detected */
#define SBC_FS26_M_VBOSUVH_I_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_M_VBOSUVH_I_SHIFT)
/* VBOS UVH event occurred */
#define SBC_FS26_M_VBOSUVH_I_EVENT           (((uint16)0x0001U) << SBC_FS26_M_VBOSUVH_I_SHIFT)

/******************************************************************************/
/* M_VSUP_MSK - Type: RW                                                      */
/******************************************************************************/

#define SBC_FS26_M_VSUP_MSK_ADDR             ((uint8)0x08U)
#define SBC_FS26_M_VSUP_MSK_DEFAULT          ((uint16)0x0000U)

/* Inhibit Interrupt when VSUP UVH event occurs */
#define SBC_FS26_M_VSUPUVH_M_MASK            ((uint16)0x0001U)
#define SBC_FS26_M_VSUPUVH_M_SHIFT           ((uint16)0x0000U)
/* Inhibit Interrupt when VSUP UV6 event occurs */
#define SBC_FS26_M_VSUPUV6_M_MASK            ((uint16)0x0002U)
#define SBC_FS26_M_VSUPUV6_M_SHIFT           ((uint16)0x0001U)
/* Inhibit Interrupt when VSUP Over Voltage event occurs */
#define SBC_FS26_M_VSUPOV_M_MASK             ((uint16)0x0004U)
#define SBC_FS26_M_VSUPOV_M_SHIFT            ((uint16)0x0002U)
/* Inhibit Interrupt when VBOS UVH event occurs */
#define SBC_FS26_M_VBOSUVH_M_MASK            ((uint16)0x0008U)
#define SBC_FS26_M_VBOSUVH_M_SHIFT           ((uint16)0x0003U)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VSUPUVH_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_VSUPUVH_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VSUPUVH_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_VSUPUVH_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VSUPUV6_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_VSUPUV6_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VSUPUV6_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_VSUPUV6_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VSUPOV_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_M_VSUPOV_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VSUPOV_M_MASKED           (((uint16)0x0001U) << SBC_FS26_M_VSUPOV_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_VBOSUVH_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_M_VBOSUVH_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_VBOSUVH_M_MASKED          (((uint16)0x0001U) << SBC_FS26_M_VBOSUVH_M_SHIFT)

/******************************************************************************/
/* M_WIO_FLG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_WIO_FLG_ADDR              ((uint8)0x09U)
#define SBC_FS26_M_WIO_FLG_DEFAULT           ((uint16)0x0000U)

/* WAKE1 event Flag */
#define SBC_FS26_M_WK1_I_MASK                ((uint16)0x0001U)
#define SBC_FS26_M_WK1_I_SHIFT               ((uint16)0x0000U)
/* WAKE2 event Flag */
#define SBC_FS26_M_WK2_I_MASK                ((uint16)0x0002U)
#define SBC_FS26_M_WK2_I_SHIFT               ((uint16)0x0001U)
/* GPIO1 event Flag */
#define SBC_FS26_M_GPIO1_I_MASK              ((uint16)0x0004U)
#define SBC_FS26_M_GPIO1_I_SHIFT             ((uint16)0x0002U)
/* GPIO2 event Flag */
#define SBC_FS26_M_GPIO2_I_MASK              ((uint16)0x0008U)
#define SBC_FS26_M_GPIO2_I_SHIFT             ((uint16)0x0003U)
/* LDT event Flag */
#define SBC_FS26_M_LDT_I_MASK                ((uint16)0x0010U)
#define SBC_FS26_M_LDT_I_SHIFT               ((uint16)0x0004U)
/* Wake-up Event Source */
#define SBC_FS26_M_WUEVENT_MASK              ((uint16)0x0F00U)
#define SBC_FS26_M_WUEVENT_SHIFT             ((uint16)0x0008U)
/* Clear Wake up Flags */
#define SBC_FS26_M_WU_CLR_MASK               ((uint16)0x8000U)
#define SBC_FS26_M_WU_CLR_SHIFT              ((uint16)0x000FU)

/* No event on WAKE1 */
#define SBC_FS26_M_WK1_I_NO_EVENT            (((uint16)0x0000U) << SBC_FS26_M_WK1_I_SHIFT)
/* Event on WAKE1 has occurred */
#define SBC_FS26_M_WK1_I_EVENT               (((uint16)0x0001U) << SBC_FS26_M_WK1_I_SHIFT)

/* No event on WAKE2 */
#define SBC_FS26_M_WK2_I_NO_EVENT            (((uint16)0x0000U) << SBC_FS26_M_WK2_I_SHIFT)
/* Event on WAKE2 has occurred */
#define SBC_FS26_M_WK2_I_EVENT               (((uint16)0x0001U) << SBC_FS26_M_WK2_I_SHIFT)

/* No event on GPIO1 */
#define SBC_FS26_M_GPIO1_I_NO_EVENT          (((uint16)0x0000U) << SBC_FS26_M_GPIO1_I_SHIFT)
/* Event on GPIO1 has occurred */
#define SBC_FS26_M_GPIO1_I_EVENT             (((uint16)0x0001U) << SBC_FS26_M_GPIO1_I_SHIFT)

/* No event on GPIO2 */
#define SBC_FS26_M_GPIO2_I_NO_EVENT          (((uint16)0x0000U) << SBC_FS26_M_GPIO2_I_SHIFT)
/* Event on GPIO2 has occurred */
#define SBC_FS26_M_GPIO2_I_EVENT             (((uint16)0x0001U) << SBC_FS26_M_GPIO2_I_SHIFT)

/* No event on LDT */
#define SBC_FS26_M_LDT_I_NO_EVENT            (((uint16)0x0000U) << SBC_FS26_M_LDT_I_SHIFT)
/* LDT Expire Event has occurred */
#define SBC_FS26_M_LDT_I_EVENT               (((uint16)0x0001U) << SBC_FS26_M_LDT_I_SHIFT)

/* No Wake up detected */
#define SBC_FS26_M_WUEVENT_NO_WAKE           (((uint16)0x0000U) << SBC_FS26_M_WUEVENT_SHIFT)
/* WAKE1 */
#define SBC_FS26_M_WUEVENT_WAKE1             (((uint16)0x0001U) << SBC_FS26_M_WUEVENT_SHIFT)
/* WAKE2 */
#define SBC_FS26_M_WUEVENT_WAKE2             (((uint16)0x0002U) << SBC_FS26_M_WUEVENT_SHIFT)
/* GPIO1 */
#define SBC_FS26_M_WUEVENT_GPIO1             (((uint16)0x0003U) << SBC_FS26_M_WUEVENT_SHIFT)
/* GPIO2 */
#define SBC_FS26_M_WUEVENT_GPIO2             (((uint16)0x0004U) << SBC_FS26_M_WUEVENT_SHIFT)
/* LDT expired */
#define SBC_FS26_M_WUEVENT_LDT_EXP           (((uint16)0x0005U) << SBC_FS26_M_WUEVENT_SHIFT)
/* SPI activity */
#define SBC_FS26_M_WUEVENT_SPI_ACTIVE        (((uint16)0x0006U) << SBC_FS26_M_WUEVENT_SHIFT)
/* Reserved */
#define SBC_FS26_M_WUEVENT_RES_7             (((uint16)0x0007U) << SBC_FS26_M_WUEVENT_SHIFT)
/* DFS Recovery */
#define SBC_FS26_M_WUEVENT_DFS_REC           (((uint16)0x0008U) << SBC_FS26_M_WUEVENT_SHIFT)
/* Reserved */
#define SBC_FS26_M_WUEVENT_RES_9             (((uint16)0x0009U) << SBC_FS26_M_WUEVENT_SHIFT)
/* Reserved */
#define SBC_FS26_M_WUEVENT_RES_10            (((uint16)0x000AU) << SBC_FS26_M_WUEVENT_SHIFT)
/* Reserved */
#define SBC_FS26_M_WUEVENT_RES_11            (((uint16)0x000BU) << SBC_FS26_M_WUEVENT_SHIFT)
/* Reserved */
#define SBC_FS26_M_WUEVENT_RES_12            (((uint16)0x000CU) << SBC_FS26_M_WUEVENT_SHIFT)
/* Reserved */
#define SBC_FS26_M_WUEVENT_RES_13            (((uint16)0x000DU) << SBC_FS26_M_WUEVENT_SHIFT)
/* Reserved */
#define SBC_FS26_M_WUEVENT_RES_14            (((uint16)0x000EU) << SBC_FS26_M_WUEVENT_SHIFT)
/* BATTERY fail */
#define SBC_FS26_M_WUEVENT_BATT_FAIL         (((uint16)0x000FU) << SBC_FS26_M_WUEVENT_SHIFT)

/* Do nothing */
#define SBC_FS26_M_WU_CLR_NOTHING            (((uint16)0x0000U) << SBC_FS26_M_WU_CLR_SHIFT)
/* Clear all Wakeup Flags */
#define SBC_FS26_M_WU_CLR_CLEAR_ALL          (((uint16)0x0001U) << SBC_FS26_M_WU_CLR_SHIFT)

/******************************************************************************/
/* M_WIO_MSK - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_WIO_MSK_ADDR              ((uint8)0x0AU)
#define SBC_FS26_M_WIO_MSK_DEFAULT           ((uint16)0x0000U)

/* Inhibit interrupt when WAKE1 event occurs */
#define SBC_FS26_M_WK1_M_MASK                ((uint16)0x0001U)
#define SBC_FS26_M_WK1_M_SHIFT               ((uint16)0x0000U)
/* Inhibit Interrupt when WAKE2 event occurs */
#define SBC_FS26_M_WK2_M_MASK                ((uint16)0x0002U)
#define SBC_FS26_M_WK2_M_SHIFT               ((uint16)0x0001U)
/* Inhibit Interrupt when GPIO1 event occurs */
#define SBC_FS26_M_GPIO1_M_MASK              ((uint16)0x0004U)
#define SBC_FS26_M_GPIO1_M_SHIFT             ((uint16)0x0002U)
/* Inhibit Interrupt when GPIO2 event occurs */
#define SBC_FS26_M_GPIO2_M_MASK              ((uint16)0x0008U)
#define SBC_FS26_M_GPIO2_M_SHIFT             ((uint16)0x0003U)
/* Inhibit Interrupt if LDT event occurs */
#define SBC_FS26_M_LDT_M_MASK                ((uint16)0x0010U)
#define SBC_FS26_M_LDT_M_SHIFT               ((uint16)0x0004U)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_WK1_M_NOT_MASKED          (((uint16)0x0000U) << SBC_FS26_M_WK1_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_WK1_M_MASKED              (((uint16)0x0001U) << SBC_FS26_M_WK1_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_WK2_M_NOT_MASKED          (((uint16)0x0000U) << SBC_FS26_M_WK2_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_WK2_M_MASKED              (((uint16)0x0001U) << SBC_FS26_M_WK2_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_GPIO1_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_M_GPIO1_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_GPIO1_M_MASKED            (((uint16)0x0001U) << SBC_FS26_M_GPIO1_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_GPIO2_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_M_GPIO2_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_GPIO2_M_MASKED            (((uint16)0x0001U) << SBC_FS26_M_GPIO2_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_LDT_M_NOT_MASKED          (((uint16)0x0000U) << SBC_FS26_M_LDT_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_LDT_M_MASKED              (((uint16)0x0001U) << SBC_FS26_M_LDT_M_SHIFT)

/******************************************************************************/
/* M_COM_FLG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_COM_FLG_ADDR              ((uint8)0x0BU)
#define SBC_FS26_M_COM_FLG_DEFAULT           ((uint16)0x0000U)

/* Interrupt flag when the MCU writes to an invalid register in the Main domain */
#define SBC_FS26_M_MSPI_REQ_I_MASK           ((uint16)0x0001U)
#define SBC_FS26_M_MSPI_REQ_I_SHIFT          ((uint16)0x0000U)
/* Interrupt flag when the Main SPI clock provides wrong number of clock pulses */
#define SBC_FS26_M_MSPI_CLK_I_MASK           ((uint16)0x0002U)
#define SBC_FS26_M_MSPI_CLK_I_SHIFT          ((uint16)0x0001U)
/* Interrupt flag when the Main SPI CRC calculation is incorrect */
#define SBC_FS26_M_MSPI_CRC_I_MASK           ((uint16)0x0004U)
#define SBC_FS26_M_MSPI_CRC_I_SHIFT          ((uint16)0x0002U)

/* Interrupt not detected */
#define SBC_FS26_M_MSPI_REQ_I_NOT_DETECTED   (((uint16)0x0000U) << SBC_FS26_M_MSPI_REQ_I_SHIFT)
/* Interrupt detected */
#define SBC_FS26_M_MSPI_REQ_I_DETECTED       (((uint16)0x0001U) << SBC_FS26_M_MSPI_REQ_I_SHIFT)

/* Interrupt not detected */
#define SBC_FS26_M_MSPI_CLK_I_NOT_DETECTED   (((uint16)0x0000U) << SBC_FS26_M_MSPI_CLK_I_SHIFT)
/* Interrupt detected */
#define SBC_FS26_M_MSPI_CLK_I_DETECTED       (((uint16)0x0001U) << SBC_FS26_M_MSPI_CLK_I_SHIFT)

/* Interrupt not detected */
#define SBC_FS26_M_MSPI_CRC_I_NOT_DETECTED   (((uint16)0x0000U) << SBC_FS26_M_MSPI_CRC_I_SHIFT)
/* Interrupt detected */
#define SBC_FS26_M_MSPI_CRC_I_DETECTED       (((uint16)0x0001U) << SBC_FS26_M_MSPI_CRC_I_SHIFT)

/******************************************************************************/
/* M_COM_MSK - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_COM_MSK_ADDR              ((uint8)0x0CU)
#define SBC_FS26_M_COM_MSK_DEFAULT           ((uint16)0x0000U)

/* Inhibit Interrupt when the MCU writes to invalid register */
#define SBC_FS26_M_MSPI_REQ_M_MASK           ((uint16)0x0001U)
#define SBC_FS26_M_MSPI_REQ_M_SHIFT          ((uint16)0x0000U)
/* Inhibit Interrupt when the SPI clock provides wrong number of clock pulses */
#define SBC_FS26_M_MSPI_CLK_M_MASK           ((uint16)0x0002U)
#define SBC_FS26_M_MSPI_CLK_M_SHIFT          ((uint16)0x0001U)
/* Inhibit Interrupt when the Main calculation is incorrect */
#define SBC_FS26_M_MSPI_CRC_M_MASK           ((uint16)0x0004U)
#define SBC_FS26_M_MSPI_CRC_M_SHIFT          ((uint16)0x0002U)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_MSPI_REQ_M_NOT_MASKED     (((uint16)0x0000U) << SBC_FS26_M_MSPI_REQ_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_MSPI_REQ_M_MASKED         (((uint16)0x0001U) << SBC_FS26_M_MSPI_REQ_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_MSPI_CLK_M_NOT_MASKED     (((uint16)0x0000U) << SBC_FS26_M_MSPI_CLK_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_MSPI_CLK_M_MASKED         (((uint16)0x0001U) << SBC_FS26_M_MSPI_CLK_M_SHIFT)

/* Interrupt NOT MASKED */
#define SBC_FS26_M_MSPI_CRC_M_NOT_MASKED     (((uint16)0x0000U) << SBC_FS26_M_MSPI_CRC_M_SHIFT)
/* Interrupt MASKED */
#define SBC_FS26_M_MSPI_CRC_M_MASKED         (((uint16)0x0001U) << SBC_FS26_M_MSPI_CRC_M_SHIFT)

/******************************************************************************/
/* M_SYS_CFG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_SYS_CFG_ADDR              ((uint8)0x0DU)
#define SBC_FS26_M_SYS_CFG_DEFAULT           ((uint16)0x0000U)

/* Frequency Spread Spectrum enable */
#define SBC_FS26_M_FSS_EN_MASK               ((uint16)0x0001U)
#define SBC_FS26_M_FSS_EN_SHIFT              ((uint16)0x0000U)
/* Frequency modulation during FSS Operation */
#define SBC_FS26_M_FSS_FMOD_MASK             ((uint16)0x0004U)
#define SBC_FS26_M_FSS_FMOD_SHIFT            ((uint16)0x0002U)
/* INTB Test pulse width */
#define SBC_FS26_M_INT_PWIDTH_MASK           ((uint16)0x0008U)
#define SBC_FS26_M_INT_PWIDTH_SHIFT          ((uint16)0x0003U)
/* Manual Test of INTB pin */
#define SBC_FS26_M_INTB_TEST_MASK            ((uint16)0x0010U)
#define SBC_FS26_M_INTB_TEST_SHIFT           ((uint16)0x0004U)
/* Clear Retry Counter */
#define SBC_FS26_M_RETRY_CLR_MASK            ((uint16)0x0080U)
#define SBC_FS26_M_RETRY_CLR_SHIFT           ((uint16)0x0007U)
/* Retry counter time (ms) */
#define SBC_FS26_M_RETRY_CNT_MASK            ((uint16)0xFF00U)
#define SBC_FS26_M_RETRY_CNT_SHIFT           ((uint16)0x0008U)

/* FSS is Disabled */
#define SBC_FS26_M_FSS_EN_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_FSS_EN_SHIFT)
/* FSS is Enabled */
#define SBC_FS26_M_FSS_EN_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_FSS_EN_SHIFT)

/* High Frequency Oscillator divided by 896 */
#define SBC_FS26_M_FSS_FMOD_DIV_896          (((uint16)0x0000U) << SBC_FS26_M_FSS_FMOD_SHIFT)
/* High Frequency Oscillator divided by 224 */
#define SBC_FS26_M_FSS_FMOD_DIV_224          (((uint16)0x0001U) << SBC_FS26_M_FSS_FMOD_SHIFT)

/* 25us */
#define SBC_FS26_M_INT_PWIDTH_25US           (((uint16)0x0000U) << SBC_FS26_M_INT_PWIDTH_SHIFT)
/* 100us */
#define SBC_FS26_M_INT_PWIDTH_100US          (((uint16)0x0001U) << SBC_FS26_M_INT_PWIDTH_SHIFT)

/* No effect */
#define SBC_FS26_M_INTB_TEST_NO_EFFECT       (((uint16)0x0000U) << SBC_FS26_M_INTB_TEST_SHIFT)
/* Enable manual test */
#define SBC_FS26_M_INTB_TEST_MANUAL          (((uint16)0x0001U) << SBC_FS26_M_INTB_TEST_SHIFT)

/* No effect */
#define SBC_FS26_M_RETRY_CLR_NO_EFFECT       (((uint16)0x0000U) << SBC_FS26_M_RETRY_CLR_SHIFT)
/* Clear Retry Counter */
#define SBC_FS26_M_RETRY_CLR_CLEAR           (((uint16)0x0001U) << SBC_FS26_M_RETRY_CLR_SHIFT)

/* 100 */
#define SBC_FS26_M_RETRY_CNT_100             (((uint16)0x0000U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 200 */
#define SBC_FS26_M_RETRY_CNT_200             (((uint16)0x0001U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 400 */
#define SBC_FS26_M_RETRY_CNT_400             (((uint16)0x0002U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 800 */
#define SBC_FS26_M_RETRY_CNT_800             (((uint16)0x0003U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 1600 */
#define SBC_FS26_M_RETRY_CNT_1600            (((uint16)0x0004U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 3200 */
#define SBC_FS26_M_RETRY_CNT_3200            (((uint16)0x0005U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 6400 */
#define SBC_FS26_M_RETRY_CNT_6400            (((uint16)0x0006U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 12800 */
#define SBC_FS26_M_RETRY_CNT_12800           (((uint16)0x0007U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 25600 */
#define SBC_FS26_M_RETRY_CNT_25600           (((uint16)0x0008U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 51200 */
#define SBC_FS26_M_RETRY_CNT_51200           (((uint16)0x0009U) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 102400 */
#define SBC_FS26_M_RETRY_CNT_102400          (((uint16)0x000AU) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 204800 */
#define SBC_FS26_M_RETRY_CNT_204800          (((uint16)0x000BU) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 409600 */
#define SBC_FS26_M_RETRY_CNT_409600          (((uint16)0x000CU) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 819200 */
#define SBC_FS26_M_RETRY_CNT_819200          (((uint16)0x000DU) << SBC_FS26_M_RETRY_CNT_SHIFT)
/* 1638400 */
#define SBC_FS26_M_RETRY_CNT_1638400         (((uint16)0x000EU) << SBC_FS26_M_RETRY_CNT_SHIFT)

/******************************************************************************/
/* M_TSD_CFG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_TSD_CFG_ADDR              ((uint8)0x0EU)
#define SBC_FS26_M_TSD_CFG_DEFAULT           ((uint16)0x0000U)

/* Deep Fail-Safe request in case of LDO1 Thermal Shutdown */
#define SBC_FS26_M_LDO1TDFS_MASK             ((uint16)0x0001U)
#define SBC_FS26_M_LDO1TDFS_SHIFT            ((uint16)0x0000U)
/* Deep Fail-Safe request in case of LDO2 Thermal Shutdown */
#define SBC_FS26_M_LDO2TDFS_MASK             ((uint16)0x0002U)
#define SBC_FS26_M_LDO2TDFS_SHIFT            ((uint16)0x0001U)
/* Deep Fail-Safe request in case of VCORE Thermal Shutdown */
#define SBC_FS26_M_CORETDFS_MASK             ((uint16)0x0004U)
#define SBC_FS26_M_CORETDFS_SHIFT            ((uint16)0x0002U)
/* Deep Fail-Safe request in case of TRK1 Thermal Shutdown */
#define SBC_FS26_M_TRK1TDFS_MASK             ((uint16)0x0008U)
#define SBC_FS26_M_TRK1TDFS_SHIFT            ((uint16)0x0003U)
/* Deep Fail-Safe request in case of TRK2 Thermal Shutdown */
#define SBC_FS26_M_TRK2TDFS_MASK             ((uint16)0x0010U)
#define SBC_FS26_M_TRK2TDFS_SHIFT            ((uint16)0x0004U)
/* Deep Fail-Safe request in case of VPRE Thermal Shutdown */
#define SBC_FS26_M_VPRETDFS_MASK             ((uint16)0x0020U)
#define SBC_FS26_M_VPRETDFS_SHIFT            ((uint16)0x0005U)

/* No effect */
#define SBC_FS26_M_LDO1TDFS_NO_EFFECT        (((uint16)0x0000U) << SBC_FS26_M_LDO1TDFS_SHIFT)
/* Request Transition */
#define SBC_FS26_M_LDO1TDFS_REQ_TRANSITION   (((uint16)0x0001U) << SBC_FS26_M_LDO1TDFS_SHIFT)

/* No effect */
#define SBC_FS26_M_LDO2TDFS_NO_EFFECT        (((uint16)0x0000U) << SBC_FS26_M_LDO2TDFS_SHIFT)
/* Request Transition */
#define SBC_FS26_M_LDO2TDFS_REQ_TRANSITION   (((uint16)0x0001U) << SBC_FS26_M_LDO2TDFS_SHIFT)

/* No effect */
#define SBC_FS26_M_CORETDFS_NO_EFFECT        (((uint16)0x0000U) << SBC_FS26_M_CORETDFS_SHIFT)
/* Request Transition */
#define SBC_FS26_M_CORETDFS_REQ_TRANSITION   (((uint16)0x0001U) << SBC_FS26_M_CORETDFS_SHIFT)

/* No effect */
#define SBC_FS26_M_TRK1TDFS_NO_EFFECT        (((uint16)0x0000U) << SBC_FS26_M_TRK1TDFS_SHIFT)
/* Request Transition */
#define SBC_FS26_M_TRK1TDFS_REQ_TRANSITION   (((uint16)0x0001U) << SBC_FS26_M_TRK1TDFS_SHIFT)

/* No effect */
#define SBC_FS26_M_TRK2TDFS_NO_EFFECT        (((uint16)0x0000U) << SBC_FS26_M_TRK2TDFS_SHIFT)
/* Request Transition */
#define SBC_FS26_M_TRK2TDFS_REQ_TRANSITION   (((uint16)0x0001U) << SBC_FS26_M_TRK2TDFS_SHIFT)

/* No effect */
#define SBC_FS26_M_VPRETDFS_NO_EFFECT        (((uint16)0x0000U) << SBC_FS26_M_VPRETDFS_SHIFT)
/* Request Transition */
#define SBC_FS26_M_VPRETDFS_REQ_TRANSITION   (((uint16)0x0001U) << SBC_FS26_M_VPRETDFS_SHIFT)

/******************************************************************************/
/* M_REG_CFG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_REG_CFG_ADDR              ((uint8)0x0FU)
#define SBC_FS26_M_REG_CFG_DEFAULT           ((uint16)0x0000U)

/* VBST output verification mode */
#define SBC_FS26_M_VBST_TMD_MASK             ((uint16)0x0001U)
#define SBC_FS26_M_VBST_TMD_SHIFT            ((uint16)0x0000U)
/* VREF Internal pulldown configuration */
#define SBC_FS26_M_VREF_PD_MASK              ((uint16)0x0002U)
#define SBC_FS26_M_VREF_PD_SHIFT             ((uint16)0x0001U)

/* VBST output is regulated to the configured voltage set by OTP */
#define SBC_FS26_M_VBST_TMD_OTP              (((uint16)0x0000U) << SBC_FS26_M_VBST_TMD_SHIFT)
/* VBST regulate to 17V to verify availability */
#define SBC_FS26_M_VBST_TMD_17V              (((uint16)0x0001U) << SBC_FS26_M_VBST_TMD_SHIFT)

/* Disable internal pulldown when VREF output is disabled */
#define SBC_FS26_M_VREF_PD_DISABLED          (((uint16)0x0000U) << SBC_FS26_M_VREF_PD_SHIFT)
/* Enable internal pulldown when VREF output is disabled */
#define SBC_FS26_M_VREF_PD_ENABLED           (((uint16)0x0001U) << SBC_FS26_M_VREF_PD_SHIFT)

/******************************************************************************/
/* M_WIO_CFG - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_WIO_CFG_ADDR              ((uint8)0x10U)
#define SBC_FS26_M_WIO_CFG_DEFAULT           ((uint16)0x0000U)

/* WAKE1 wake-up enabled */
#define SBC_FS26_M_WK1WUEN_MASK              ((uint16)0x0001U)
#define SBC_FS26_M_WK1WUEN_SHIFT             ((uint16)0x0000U)
/* WAKE2 wake-up enabled */
#define SBC_FS26_M_WK2WUEN_MASK              ((uint16)0x0002U)
#define SBC_FS26_M_WK2WUEN_SHIFT             ((uint16)0x0001U)
/* GPIO1 wake-up enabled */
#define SBC_FS26_M_GPIO1WUEN_MASK            ((uint16)0x0004U)
#define SBC_FS26_M_GPIO1WUEN_SHIFT           ((uint16)0x0002U)
/* GPIO2 wake-up enabled */
#define SBC_FS26_M_GPIO2WUEN_MASK            ((uint16)0x0008U)
#define SBC_FS26_M_GPIO2WUEN_SHIFT           ((uint16)0x0003U)
/* Long Duration Timer wake-up enabled */
#define SBC_FS26_M_LDTWUEN_MASK              ((uint16)0x0010U)
#define SBC_FS26_M_LDTWUEN_SHIFT             ((uint16)0x0004U)
/* CSB Transition wake-up enabled */
#define SBC_FS26_M_CSBWUEN_MASK              ((uint16)0x0020U)
#define SBC_FS26_M_CSBWUEN_SHIFT             ((uint16)0x0005U)
/* WAKE1 event detection polarity */
#define SBC_FS26_M_WAKE1POL_MASK             ((uint16)0x0100U)
#define SBC_FS26_M_WAKE1POL_SHIFT            ((uint16)0x0008U)
/* WAKE2 event detection polarity */
#define SBC_FS26_M_WAKE2POL_MASK             ((uint16)0x0200U)
#define SBC_FS26_M_WAKE2POL_SHIFT            ((uint16)0x0009U)
/* GPIO1 event detection polarity */
#define SBC_FS26_M_GPIO1WUPOL_MASK           ((uint16)0x0400U)
#define SBC_FS26_M_GPIO1WUPOL_SHIFT          ((uint16)0x000AU)
/* GPIO2 event detection polarity */
#define SBC_FS26_M_GPIO2WUPOL_MASK           ((uint16)0x0800U)
#define SBC_FS26_M_GPIO2WUPOL_SHIFT          ((uint16)0x000BU)

/* Enabled */
#define SBC_FS26_M_WK1WUEN_ENABLED           (((uint16)0x0001U) << SBC_FS26_M_WK1WUEN_SHIFT)
/* Disabled */
#define SBC_FS26_M_WK1WUEN_DISABLED          (((uint16)0x0000U) << SBC_FS26_M_WK1WUEN_SHIFT)

/* Enabled */
#define SBC_FS26_M_WK2WUEN_ENABLED           (((uint16)0x0001U) << SBC_FS26_M_WK2WUEN_SHIFT)
/* Disabled */
#define SBC_FS26_M_WK2WUEN_DISABLED          (((uint16)0x0000U) << SBC_FS26_M_WK2WUEN_SHIFT)

/* Enabled */
#define SBC_FS26_M_GPIO1WUEN_ENABLED         (((uint16)0x0001U) << SBC_FS26_M_GPIO1WUEN_SHIFT)
/* Disabled */
#define SBC_FS26_M_GPIO1WUEN_DISABLED        (((uint16)0x0000U) << SBC_FS26_M_GPIO1WUEN_SHIFT)

/* Enabled */
#define SBC_FS26_M_GPIO2WUEN_ENABLED         (((uint16)0x0001U) << SBC_FS26_M_GPIO2WUEN_SHIFT)
/* Disabled */
#define SBC_FS26_M_GPIO2WUEN_DISABLED        (((uint16)0x0000U) << SBC_FS26_M_GPIO2WUEN_SHIFT)

/* Enabled */
#define SBC_FS26_M_LDTWUEN_ENABLED           (((uint16)0x0001U) << SBC_FS26_M_LDTWUEN_SHIFT)
/* Disabled */
#define SBC_FS26_M_LDTWUEN_DISABLED          (((uint16)0x0000U) << SBC_FS26_M_LDTWUEN_SHIFT)

/* Enabled */
#define SBC_FS26_M_CSBWUEN_ENABLED           (((uint16)0x0001U) << SBC_FS26_M_CSBWUEN_SHIFT)
/* Disabled */
#define SBC_FS26_M_CSBWUEN_DISABLED          (((uint16)0x0000U) << SBC_FS26_M_CSBWUEN_SHIFT)

/* High */
#define SBC_FS26_M_WAKE1POL_HIGH             (((uint16)0x0000U) << SBC_FS26_M_WAKE1POL_SHIFT)
/* Low */
#define SBC_FS26_M_WAKE1POL_LOW              (((uint16)0x0001U) << SBC_FS26_M_WAKE1POL_SHIFT)

/* High */
#define SBC_FS26_M_WAKE2POL_HIGH             (((uint16)0x0000U) << SBC_FS26_M_WAKE2POL_SHIFT)
/* Low */
#define SBC_FS26_M_WAKE2POL_LOW              (((uint16)0x0001U) << SBC_FS26_M_WAKE2POL_SHIFT)

/* High */
#define SBC_FS26_M_GPIO1WUPOL_HIGH           (((uint16)0x0000U) << SBC_FS26_M_GPIO1WUPOL_SHIFT)
/* Low */
#define SBC_FS26_M_GPIO1WUPOL_LOW            (((uint16)0x0001U) << SBC_FS26_M_GPIO1WUPOL_SHIFT)

/* High */
#define SBC_FS26_M_GPIO2WUPOL_HIGH           (((uint16)0x0000U) << SBC_FS26_M_GPIO2WUPOL_SHIFT)
/* Low */
#define SBC_FS26_M_GPIO2WUPOL_LOW            (((uint16)0x0001U) << SBC_FS26_M_GPIO2WUPOL_SHIFT)

/******************************************************************************/
/* M_REG_CTRL1 - Type: RW                                                     */
/******************************************************************************/

#define SBC_FS26_M_REG_CTRL1_ADDR            ((uint8)0x11U)
#define SBC_FS26_M_REG_CTRL1_DEFAULT         ((uint16)0x0000U)

/* LDO1 Enable request */
#define SBC_FS26_M_LDO1EN_MASK               ((uint16)0x0001U)
#define SBC_FS26_M_LDO1EN_SHIFT              ((uint16)0x0000U)
/* LDO2 Enable request */
#define SBC_FS26_M_LDO2EN_MASK               ((uint16)0x0002U)
#define SBC_FS26_M_LDO2EN_SHIFT              ((uint16)0x0001U)
/* VCORE Enable request */
#define SBC_FS26_M_COREEN_MASK               ((uint16)0x0004U)
#define SBC_FS26_M_COREEN_SHIFT              ((uint16)0x0002U)
/* TRK1 Enable request */
#define SBC_FS26_M_TRK1EN_MASK               ((uint16)0x0008U)
#define SBC_FS26_M_TRK1EN_SHIFT              ((uint16)0x0003U)
/* TRK2 Enable request */
#define SBC_FS26_M_TRK2EN_MASK               ((uint16)0x0010U)
#define SBC_FS26_M_TRK2EN_SHIFT              ((uint16)0x0004U)
/* VBST Enable request */
#define SBC_FS26_M_VBSTEN_MASK               ((uint16)0x0040U)
#define SBC_FS26_M_VBSTEN_SHIFT              ((uint16)0x0006U)
/* VREF Enable request */
#define SBC_FS26_M_VREFEN_MASK               ((uint16)0x0080U)
#define SBC_FS26_M_VREFEN_SHIFT              ((uint16)0x0007U)
/* Request GPIO1 pin High */
#define SBC_FS26_M_GPIO1HI_MASK              ((uint16)0x0100U)
#define SBC_FS26_M_GPIO1HI_SHIFT             ((uint16)0x0008U)
/* Request GPIO2 pin High */
#define SBC_FS26_M_GPIO2HI_MASK              ((uint16)0x0200U)
#define SBC_FS26_M_GPIO2HI_SHIFT             ((uint16)0x0009U)
/* Configure GPIO1 state in STANDBY mode */
#define SBC_FS26_M_GPIO1LP_ON_MASK           ((uint16)0x1000U)
#define SBC_FS26_M_GPIO1LP_ON_SHIFT          ((uint16)0x000CU)
/* Configure GPIO2 state in STANDBY mode */
#define SBC_FS26_M_GPIO2LP_ON_MASK           ((uint16)0x2000U)
#define SBC_FS26_M_GPIO2LP_ON_SHIFT          ((uint16)0x000DU)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_LDO1EN_NO_EFFECT          (((uint16)0x0000U) << SBC_FS26_M_LDO1EN_SHIFT)
/* LDO1 Enable request */
#define SBC_FS26_M_LDO1EN_REQ                (((uint16)0x0001U) << SBC_FS26_M_LDO1EN_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_LDO2EN_NO_EFFECT          (((uint16)0x0000U) << SBC_FS26_M_LDO2EN_SHIFT)
/* LDO2 Enable request */
#define SBC_FS26_M_LDO2EN_REQ                (((uint16)0x0001U) << SBC_FS26_M_LDO2EN_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_COREEN_NO_EFFECT          (((uint16)0x0000U) << SBC_FS26_M_COREEN_SHIFT)
/* VCORE Enable request */
#define SBC_FS26_M_COREEN_REQ                (((uint16)0x0001U) << SBC_FS26_M_COREEN_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_TRK1EN_NO_EFFECT          (((uint16)0x0000U) << SBC_FS26_M_TRK1EN_SHIFT)
/* TRK1 Enable request */
#define SBC_FS26_M_TRK1EN_REQ                (((uint16)0x0001U) << SBC_FS26_M_TRK1EN_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_TRK2EN_NO_EFFECT          (((uint16)0x0000U) << SBC_FS26_M_TRK2EN_SHIFT)
/* TRK2 Enable request */
#define SBC_FS26_M_TRK2EN_REQ                (((uint16)0x0001U) << SBC_FS26_M_TRK2EN_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_VBSTEN_NO_EFFECT          (((uint16)0x0000U) << SBC_FS26_M_VBSTEN_SHIFT)
/* VBST Enable request */
#define SBC_FS26_M_VBSTEN_REQ                (((uint16)0x0001U) << SBC_FS26_M_VBSTEN_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_VREFEN_NO_EFFECT          (((uint16)0x0000U) << SBC_FS26_M_VREFEN_SHIFT)
/* VREF Enable request */
#define SBC_FS26_M_VREFEN_REQ                (((uint16)0x0001U) << SBC_FS26_M_VREFEN_SHIFT)

/* No effect (GPIO1 remains in current state) */
#define SBC_FS26_M_GPIO1HI_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_GPIO1HI_SHIFT)
/* GPIO1 set high */
#define SBC_FS26_M_GPIO1HI_REQ               (((uint16)0x0001U) << SBC_FS26_M_GPIO1HI_SHIFT)

/* No effect (GPIO2 remains in current state) */
#define SBC_FS26_M_GPIO2HI_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_GPIO2HI_SHIFT)
/* GPIO2 set high */
#define SBC_FS26_M_GPIO2HI_REQ               (((uint16)0x0001U) << SBC_FS26_M_GPIO2HI_SHIFT)

/* Follow the power down slot configuration */
#define SBC_FS26_M_GPIO1LP_ON_PD_SLOT        (((uint16)0x0000U) << SBC_FS26_M_GPIO1LP_ON_SHIFT)
/* Keep GPIO1 in the same state as it was in NORMAL mode */
#define SBC_FS26_M_GPIO1LP_ON_NORMAL         (((uint16)0x0001U) << SBC_FS26_M_GPIO1LP_ON_SHIFT)

/* Follow the power down slot configuration */
#define SBC_FS26_M_GPIO2LP_ON_PD_SLOT        (((uint16)0x0000U) << SBC_FS26_M_GPIO2LP_ON_SHIFT)
/* Keep GPIO2 in the same state as it was in NORMAL mode */
#define SBC_FS26_M_GPIO2LP_ON_NORMAL         (((uint16)0x0001U) << SBC_FS26_M_GPIO2LP_ON_SHIFT)

/******************************************************************************/
/* M_REG_CTRL2 - Type: RW                                                     */
/******************************************************************************/

#define SBC_FS26_M_REG_CTRL2_ADDR            ((uint8)0x12U)
#define SBC_FS26_M_REG_CTRL2_DEFAULT         ((uint16)0x0000U)

/* LDO1 Disable request */
#define SBC_FS26_M_LDO1DIS_MASK              ((uint16)0x0001U)
#define SBC_FS26_M_LDO1DIS_SHIFT             ((uint16)0x0000U)
/* LDO2 Disable request */
#define SBC_FS26_M_LDO2DIS_MASK              ((uint16)0x0002U)
#define SBC_FS26_M_LDO2DIS_SHIFT             ((uint16)0x0001U)
/* VCORE Disable request */
#define SBC_FS26_M_COREDIS_MASK              ((uint16)0x0004U)
#define SBC_FS26_M_COREDIS_SHIFT             ((uint16)0x0002U)
/* TRK1 Disable request */
#define SBC_FS26_M_TRK1DIS_MASK              ((uint16)0x0008U)
#define SBC_FS26_M_TRK1DIS_SHIFT             ((uint16)0x0003U)
/* TRK2 Disable request */
#define SBC_FS26_M_TRK2DIS_MASK              ((uint16)0x0010U)
#define SBC_FS26_M_TRK2DIS_SHIFT             ((uint16)0x0004U)
/* VBST Disable request */
#define SBC_FS26_M_VBSTDIS_MASK              ((uint16)0x0040U)
#define SBC_FS26_M_VBSTDIS_SHIFT             ((uint16)0x0006U)
/* VREF Disable request */
#define SBC_FS26_M_VREFDIS_MASK              ((uint16)0x0080U)
#define SBC_FS26_M_VREFDIS_SHIFT             ((uint16)0x0007U)
/* Request GPIO1 pin Low */
#define SBC_FS26_M_GPIO1LO_MASK              ((uint16)0x0100U)
#define SBC_FS26_M_GPIO1LO_SHIFT             ((uint16)0x0008U)
/* Request GPIO2 pin Low */
#define SBC_FS26_M_GPIO2LO_MASK              ((uint16)0x0200U)
#define SBC_FS26_M_GPIO2LO_SHIFT             ((uint16)0x0009U)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_LDO1DIS_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_LDO1DIS_SHIFT)
/* LDO1 Disable request */
#define SBC_FS26_M_LDO1DIS_REQ               (((uint16)0x0001U) << SBC_FS26_M_LDO1DIS_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_LDO2DIS_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_LDO2DIS_SHIFT)
/* LDO2 Disable request */
#define SBC_FS26_M_LDO2DIS_REQ               (((uint16)0x0001U) << SBC_FS26_M_LDO2DIS_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_COREDIS_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_COREDIS_SHIFT)
/* VCORE Disable request */
#define SBC_FS26_M_COREDIS_REQ               (((uint16)0x0001U) << SBC_FS26_M_COREDIS_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_TRK1DIS_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_TRK1DIS_SHIFT)
/* TRK1 Disable request */
#define SBC_FS26_M_TRK1DIS_REQ               (((uint16)0x0001U) << SBC_FS26_M_TRK1DIS_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_TRK2DIS_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_TRK2DIS_SHIFT)
/* TRK2 Disable request */
#define SBC_FS26_M_TRK2DIS_REQ               (((uint16)0x0001U) << SBC_FS26_M_TRK2DIS_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_VBSTDIS_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_VBSTDIS_SHIFT)
/* VBST Disable request */
#define SBC_FS26_M_VBSTDIS_REQ               (((uint16)0x0001U) << SBC_FS26_M_VBSTDIS_SHIFT)

/* No effect (Regulator remain in its current state) */
#define SBC_FS26_M_VREFDIS_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_VREFDIS_SHIFT)
/* VREF Disable request */
#define SBC_FS26_M_VREFDIS_REQ               (((uint16)0x0001U) << SBC_FS26_M_VREFDIS_SHIFT)

/* No effect (GPIO1 remains in current state) */
#define SBC_FS26_M_GPIO1LO_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_GPIO1LO_SHIFT)
/* GPIO1 set low */
#define SBC_FS26_M_GPIO1LO_REQ               (((uint16)0x0001U) << SBC_FS26_M_GPIO1LO_SHIFT)

/* No effect (GPIO2 remains in current state) */
#define SBC_FS26_M_GPIO2LO_NO_EFFECT         (((uint16)0x0000U) << SBC_FS26_M_GPIO2LO_SHIFT)
/* GPIO2 set low */
#define SBC_FS26_M_GPIO2LO_REQ               (((uint16)0x0001U) << SBC_FS26_M_GPIO2LO_SHIFT)

/******************************************************************************/
/* M_AMUX_CTRL - Type: RW                                                     */
/******************************************************************************/

#define SBC_FS26_M_AMUX_CTRL_ADDR            ((uint8)0x13U)
#define SBC_FS26_M_AMUX_CTRL_DEFAULT         ((uint16)0x0000U)

/* AMUX Input Channel Selection */
#define SBC_FS26_M_AMUX_MASK                 ((uint16)0x001FU)
#define SBC_FS26_M_AMUX_SHIFT                ((uint16)0x0000U)
/* Selection of divider ratio */
#define SBC_FS26_M_AMUX_DIV_MASK             ((uint16)0x0020U)
#define SBC_FS26_M_AMUX_DIV_SHIFT            ((uint16)0x0005U)
/* Enable AMUX block */
#define SBC_FS26_M_AMUX_EN_MASK              ((uint16)0x0040U)
#define SBC_FS26_M_AMUX_EN_SHIFT             ((uint16)0x0006U)

/* Disabled with AMUX pin in Hi-Z */
#define SBC_FS26_M_AMUX_DISABLED             (((uint16)0x0000U) << SBC_FS26_M_AMUX_SHIFT)
/* Low Power Bangap1 */
#define SBC_FS26_M_AMUX_LP_BANDGAP           (((uint16)0x0001U) << SBC_FS26_M_AMUX_SHIFT)
/* Main Bandgap2 */
#define SBC_FS26_M_AMUX_MAIN_BANDGAP         (((uint16)0x0002U) << SBC_FS26_M_AMUX_SHIFT)
/* Fail Safe Bandgap */
#define SBC_FS26_M_AMUX_FS_BANDGAP           (((uint16)0x0003U) << SBC_FS26_M_AMUX_SHIFT)
/* Vana: Internal Main analog voltage supply */
#define SBC_FS26_M_AMUX_VANA                 (((uint16)0x0004U) << SBC_FS26_M_AMUX_SHIFT)
/* Vdig: internal Main digital voltage supply */
#define SBC_FS26_M_AMUX_VDIG                 (((uint16)0x0005U) << SBC_FS26_M_AMUX_SHIFT)
/* Vdig_fs: internal Fail Safe digital voltage supply */
#define SBC_FS26_M_AMUX_VDIG_FS              (((uint16)0x0006U) << SBC_FS26_M_AMUX_SHIFT)
/* VCORE Voltage */
#define SBC_FS26_M_AMUX_VCORE                (((uint16)0x0007U) << SBC_FS26_M_AMUX_SHIFT)
/* VPRE voltage */
#define SBC_FS26_M_AMUX_VPRE                 (((uint16)0x0008U) << SBC_FS26_M_AMUX_SHIFT)
/* LDO1 voltage */
#define SBC_FS26_M_AMUX_LDO1                 (((uint16)0x0009U) << SBC_FS26_M_AMUX_SHIFT)
/* LDO2 voltage */
#define SBC_FS26_M_AMUX_LDO2                 (((uint16)0x000AU) << SBC_FS26_M_AMUX_SHIFT)
/* VREF voltage */
#define SBC_FS26_M_AMUX_VREF                 (((uint16)0x000BU) << SBC_FS26_M_AMUX_SHIFT)
/* TRK1 voltage */
#define SBC_FS26_M_AMUX_TRK1                 (((uint16)0x000CU) << SBC_FS26_M_AMUX_SHIFT)
/* TRK2 voltage */
#define SBC_FS26_M_AMUX_TRK2                 (((uint16)0x000DU) << SBC_FS26_M_AMUX_SHIFT)
/* VDDIO voltage */
#define SBC_FS26_M_AMUX_VDDIO                (((uint16)0x000EU) << SBC_FS26_M_AMUX_SHIFT)
/* VBOS internal voltage */
#define SBC_FS26_M_AMUX_VBOS                 (((uint16)0x000FU) << SBC_FS26_M_AMUX_SHIFT)
/* VBST voltage (divider ratio configurable by SPI) */
#define SBC_FS26_M_AMUX_VBST                 (((uint16)0x0010U) << SBC_FS26_M_AMUX_SHIFT)
/* VSUP voltage (divider ratio configurable by SPI) */
#define SBC_FS26_M_AMUX_VSUP                 (((uint16)0x0011U) << SBC_FS26_M_AMUX_SHIFT)
/* WAKE1 voltage (divider ratio configurable by SPI) */
#define SBC_FS26_M_AMUX_WAKE1                (((uint16)0x0012U) << SBC_FS26_M_AMUX_SHIFT)
/* WAKE2 voltage (divider ratio configurable by SPI) */
#define SBC_FS26_M_AMUX_WAKE2                (((uint16)0x0013U) << SBC_FS26_M_AMUX_SHIFT)
/* GPIO1 voltage (divider ratio configurable by SPI) */
#define SBC_FS26_M_AMUX_GPIO1                (((uint16)0x0014U) << SBC_FS26_M_AMUX_SHIFT)
/* GPIO2 voltage (divider ratio configurable by SPI) */
#define SBC_FS26_M_AMUX_GPIO2                (((uint16)0x0015U) << SBC_FS26_M_AMUX_SHIFT)
/* BATSENSE voltage (divider ratio configurable by SPI) */
#define SBC_FS26_M_AMUX_BATSENSE             (((uint16)0x0016U) << SBC_FS26_M_AMUX_SHIFT)
/* Die Temperature Sensor T(캜) = [(VAMUX � VTEMP25) / VTEMP_COEFF ] + 25 */
#define SBC_FS26_M_AMUX_DIE_TEMP             (((uint16)0x0017U) << SBC_FS26_M_AMUX_SHIFT)
/* VCORE Temperature sensor */
#define SBC_FS26_M_AMUX_VCORE_TEMP           (((uint16)0x0018U) << SBC_FS26_M_AMUX_SHIFT)
/* VPRE Temperature sensor */
#define SBC_FS26_M_AMUX_VPRE_TEMP            (((uint16)0x0019U) << SBC_FS26_M_AMUX_SHIFT)
/* LDO1 Temperature sensor */
#define SBC_FS26_M_AMUX_LDO1_TEMP            (((uint16)0x001AU) << SBC_FS26_M_AMUX_SHIFT)
/* LDO2 Temperature sensor */
#define SBC_FS26_M_AMUX_LDO2_TEMP            (((uint16)0x001BU) << SBC_FS26_M_AMUX_SHIFT)
/* TRK1 Temperature sensor */
#define SBC_FS26_M_AMUX_TRK1_TEMP            (((uint16)0x001CU) << SBC_FS26_M_AMUX_SHIFT)
/* TRK2 Temperature sensor */
#define SBC_FS26_M_AMUX_TRK2_TEMP            (((uint16)0x001DU) << SBC_FS26_M_AMUX_SHIFT)
/* GPIO1 Temperature sensor */
#define SBC_FS26_M_AMUX_GPIO1_TEMP           (((uint16)0x001EU) << SBC_FS26_M_AMUX_SHIFT)
/* Reserved */
#define SBC_FS26_M_AMUX_RES                  (((uint16)0x001FU) << SBC_FS26_M_AMUX_SHIFT)

/* Divider ratio option 0 */
#define SBC_FS26_M_AMUX_DIV_0                (((uint16)0x0000U) << SBC_FS26_M_AMUX_DIV_SHIFT)
/* Divider ratio option 1 */
#define SBC_FS26_M_AMUX_DIV_1                (((uint16)0x0001U) << SBC_FS26_M_AMUX_DIV_SHIFT)

/* Disable AMUX block and pin is pulled-down to ground */
#define SBC_FS26_M_AMUX_EN_DISABLED          (((uint16)0x0000U) << SBC_FS26_M_AMUX_EN_SHIFT)
/* Enable AMUX block */
#define SBC_FS26_M_AMUX_EN_ENABLED           (((uint16)0x0001U) << SBC_FS26_M_AMUX_EN_SHIFT)

/******************************************************************************/
/* M_LDT_CFG1 - Type: RW                                                      */
/******************************************************************************/

#define SBC_FS26_M_LDT_CFG1_ADDR             ((uint8)0x14U)
#define SBC_FS26_M_LDT_CFG1_DEFAULT          ((uint16)0x0000U)

/* After running LDT timer value in NORMAL mode */
#define SBC_FS26_M_LDT_AFTER_RUN_MASK        ((uint16)0xFFFFU)
#define SBC_FS26_M_LDT_AFTER_RUN_SHIFT       ((uint16)0x0000U)

/******************************************************************************/
/* M_LDT_CFG2 - Type: RW                                                      */
/******************************************************************************/

#define SBC_FS26_M_LDT_CFG2_ADDR             ((uint8)0x15U)
#define SBC_FS26_M_LDT_CFG2_DEFAULT          ((uint16)0x0000U)

/* 16 less significant bits for the wake up with the Long Duration Timer */
#define SBC_FS26_M_LDT_WUP_L_MASK            ((uint16)0xFFFFU)
#define SBC_FS26_M_LDT_WUP_L_SHIFT           ((uint16)0x0000U)

/******************************************************************************/
/* M_LDT_CFG3 - Type: RW                                                      */
/******************************************************************************/

#define SBC_FS26_M_LDT_CFG3_ADDR             ((uint8)0x16U)
#define SBC_FS26_M_LDT_CFG3_DEFAULT          ((uint16)0x0000U)

/* 8 most significant bit for the wake up with the Long Duration Timer */
#define SBC_FS26_M_LDT_WUP_H_MASK            ((uint16)0x00FFU)
#define SBC_FS26_M_LDT_WUP_H_SHIFT           ((uint16)0x0000U)

/******************************************************************************/
/* M_LDT_CTRL - Type: RW                                                      */
/******************************************************************************/

#define SBC_FS26_M_LDT_CTRL_ADDR             ((uint8)0x17U)
#define SBC_FS26_M_LDT_CTRL_DEFAULT          ((uint16)0x0000U)

/* LDT Status */
#define SBC_FS26_M_LDT_RUN_MASK              ((uint16)0x0001U)
#define SBC_FS26_M_LDT_RUN_SHIFT             ((uint16)0x0000U)
/* Start LDT Timer operation */
#define SBC_FS26_M_LDT_EN_MASK               ((uint16)0x0002U)
#define SBC_FS26_M_LDT_EN_SHIFT              ((uint16)0x0001U)
/* Set operation mode */
#define SBC_FS26_M_LDT_MODE_MASK             ((uint16)0x0004U)
#define SBC_FS26_M_LDT_MODE_SHIFT            ((uint16)0x0002U)
/* LDT timer read selection */
#define SBC_FS26_M_LDT_SEL_MASK              ((uint16)0x0008U)
#define SBC_FS26_M_LDT_SEL_SHIFT             ((uint16)0x0003U)
/* LDT function selection */
#define SBC_FS26_M_LDT_FNCT_MASK             ((uint16)0x0070U)
#define SBC_FS26_M_LDT_FNCT_SHIFT            ((uint16)0x0004U)

/* LDT is disabled or not counting */
#define SBC_FS26_M_LDT_RUN_DISABLED          (((uint16)0x0000U) << SBC_FS26_M_LDT_RUN_SHIFT)
/* LDT is Enabled and count is in progress */
#define SBC_FS26_M_LDT_RUN_ENABLED           (((uint16)0x0001U) << SBC_FS26_M_LDT_RUN_SHIFT)

/* Disable LDT */
#define SBC_FS26_M_LDT_EN_DISABLED           (((uint16)0x0000U) << SBC_FS26_M_LDT_EN_SHIFT)
/* LDT starts counting */
#define SBC_FS26_M_LDT_EN_ENABLED            (((uint16)0x0001U) << SBC_FS26_M_LDT_EN_SHIFT)

/* Set LDT to long count */
#define SBC_FS26_M_LDT_MODE_LONG             (((uint16)0x0000U) << SBC_FS26_M_LDT_MODE_SHIFT)
/* Set LDT to short count */
#define SBC_FS26_M_LDT_MODE_SHORT            (((uint16)0x0001U) << SBC_FS26_M_LDT_MODE_SHIFT)

/* Read/Sets Target value of Wake-up LDT timer */
#define SBC_FS26_M_LDT_SEL_TARGET            (((uint16)0x0000U) << SBC_FS26_M_LDT_SEL_SHIFT)
/* Read real time value of 24-bit Timer */
#define SBC_FS26_M_LDT_SEL_REALTIME          (((uint16)0x0001U) << SBC_FS26_M_LDT_SEL_SHIFT)

/* Function 1 */
#define SBC_FS26_M_LDT_FNCT_1                (((uint16)0x0000U) << SBC_FS26_M_LDT_FNCT_SHIFT)
/* Function 2 */
#define SBC_FS26_M_LDT_FNCT_2                (((uint16)0x0001U) << SBC_FS26_M_LDT_FNCT_SHIFT)
/* Function 3 */
#define SBC_FS26_M_LDT_FNCT_3                (((uint16)0x0002U) << SBC_FS26_M_LDT_FNCT_SHIFT)
/* Function 4 */
#define SBC_FS26_M_LDT_FNCT_4                (((uint16)0x0003U) << SBC_FS26_M_LDT_FNCT_SHIFT)
/* Function 5 */
#define SBC_FS26_M_LDT_FNCT_5                (((uint16)0x0004U) << SBC_FS26_M_LDT_FNCT_SHIFT)
/* Reserved */
#define SBC_FS26_M_LDT_FNCT_RES_5            (((uint16)0x0005U) << SBC_FS26_M_LDT_FNCT_SHIFT)
/* Reserved */
#define SBC_FS26_M_LDT_FNCT_RES_6            (((uint16)0x0006U) << SBC_FS26_M_LDT_FNCT_SHIFT)
/* Reserved */
#define SBC_FS26_M_LDT_FNCT_RES_7            (((uint16)0x0007U) << SBC_FS26_M_LDT_FNCT_SHIFT)

/******************************************************************************/
/* M_MEMORY0 - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_MEMORY0_ADDR              ((uint8)0x18U)
#define SBC_FS26_M_MEMORY0_DEFAULT           ((uint16)0x0000U)

/* Free 16 bits for application data storage, MEM0 stored data */
#define SBC_FS26_M_MEM0_MASK                 ((uint16)0xFFFFU)
#define SBC_FS26_M_MEM0_SHIFT                ((uint16)0x0000U)

/******************************************************************************/
/* M_MEMORY1 - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_M_MEMORY1_ADDR              ((uint8)0x19U)
#define SBC_FS26_M_MEMORY1_DEFAULT           ((uint16)0x0000U)

/* Free 16 bits for application data storage, MEM1 stored data */
#define SBC_FS26_M_MEM1_MASK                 ((uint16)0xFFFFU)
#define SBC_FS26_M_MEM1_SHIFT                ((uint16)0x0000U)

/******************************************************************************/
/* FS_GRL_FLAGS - Type: R                                                     */
/******************************************************************************/

#define SBC_FS26_FS_GRL_FLAGS_ADDR           ((uint8)0x00U)
#define SBC_FS26_FS_GRL_FLAGS_DEFAULT        ((uint16)0x0000U)

/* Report an issue on BIST (Logical or Analog) */
#define SBC_FS26_FS_FS_BIST_G_MASK           ((uint16)0x0800U)
#define SBC_FS26_FS_FS_BIST_G_SHIFT          ((uint16)0x000BU)
/* Report an issue in one of the voltage monitoring (OV or UV) */
#define SBC_FS26_FS_FS_REG_OVUV_G_MASK       ((uint16)0x1000U)
#define SBC_FS26_FS_FS_REG_OVUV_G_SHIFT      ((uint16)0x000CU)
/* Report an issue in one of the Fail Safe IOs */
#define SBC_FS26_FS_FS_IO_G_MASK             ((uint16)0x2000U)
#define SBC_FS26_FS_FS_IO_G_SHIFT            ((uint16)0x000DU)
/* Report an issue on the Watchdog Refresh */
#define SBC_FS26_FS_FS_WD_G_MASK             ((uint16)0x4000U)
#define SBC_FS26_FS_FS_WD_G_SHIFT            ((uint16)0x000EU)
/* Report an issue in the communication (SPI) */
#define SBC_FS26_FS_FS_COM_G_MASK            ((uint16)0x8000U)
#define SBC_FS26_FS_FS_COM_G_SHIFT           ((uint16)0x000FU)

/* No Failure */
#define SBC_FS26_FS_FS_BIST_G_NO_FAILURE     (((uint16)0x0000U) << SBC_FS26_FS_FS_BIST_G_SHIFT)
/* Failure */
#define SBC_FS26_FS_FS_BIST_G_FAILURE        (((uint16)0x0001U) << SBC_FS26_FS_FS_BIST_G_SHIFT)

/* No Failure */
#define SBC_FS26_FS_FS_REG_OVUV_G_NO_FAILURE (((uint16)0x0000U) << SBC_FS26_FS_FS_REG_OVUV_G_SHIFT)
/* Failure */
#define SBC_FS26_FS_FS_REG_OVUV_G_FAILURE    (((uint16)0x0001U) << SBC_FS26_FS_FS_REG_OVUV_G_SHIFT)

/* No Failure */
#define SBC_FS26_FS_FS_IO_G_NO_FAILURE       (((uint16)0x0000U) << SBC_FS26_FS_FS_IO_G_SHIFT)
/* Failure */
#define SBC_FS26_FS_FS_IO_G_FAILURE          (((uint16)0x0001U) << SBC_FS26_FS_FS_IO_G_SHIFT)

/* Good WD Refresh */
#define SBC_FS26_FS_FS_WD_G_GOOD_REFRESH     (((uint16)0x0000U) << SBC_FS26_FS_FS_WD_G_SHIFT)
/* Bad WD Refresh */
#define SBC_FS26_FS_FS_WD_G_BAD_REFRESH      (((uint16)0x0001U) << SBC_FS26_FS_FS_WD_G_SHIFT)

/* No Failure */
#define SBC_FS26_FS_FS_COM_G_NO_FAILURE      (((uint16)0x0000U) << SBC_FS26_FS_FS_COM_G_SHIFT)
/* Failure */
#define SBC_FS26_FS_FS_COM_G_FAILURE         (((uint16)0x0001U) << SBC_FS26_FS_FS_COM_G_SHIFT)

/******************************************************************************/
/* FS_I_OVUV_SAFE_REACTION1 - Type: RW                                        */
/******************************************************************************/

#define SBC_FS26_FS_I_OVUV_SAFE_REACTION1_ADDR    ((uint8)0x01U)
#define SBC_FS26_FS_I_OVUV_SAFE_REACTION1_DEFAULT ((uint16)0x9999U)

/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_LDO2 */
#define SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_MASK  ((uint16)0x0003U)
#define SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_SHIFT ((uint16)0x0000U)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_LDO2 */
#define SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_MASK  ((uint16)0x000CU)
#define SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_SHIFT ((uint16)0x0002U)
/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_LDO1 */
#define SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_MASK  ((uint16)0x0030U)
#define SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_SHIFT ((uint16)0x0004U)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_LDO1 */
#define SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_MASK  ((uint16)0x00C0U)
#define SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_SHIFT ((uint16)0x0006U)
/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_CORE */
#define SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_MASK  ((uint16)0x0300U)
#define SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_SHIFT ((uint16)0x0008U)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_CORE */
#define SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_MASK  ((uint16)0x0C00U)
#define SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_SHIFT ((uint16)0x000AU)
/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_PRE */
#define SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_MASK   ((uint16)0x3000U)
#define SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_SHIFT  ((uint16)0x000CU)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_PRE */
#define SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_MASK   ((uint16)0xC000U)
#define SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_SHIFT  ((uint16)0x000EU)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_SHIFT)
/* VMON_LDO2 UV asserts FS0b only */
#define SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_SHIFT)
/* VMON_LDO2 UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_LDO2_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_SHIFT)
/* VMON_LDO2 OV asserts FS0b only */
#define SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_SHIFT)
/* VMON_LDO2 OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_LDO2_OV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_SHIFT)
/* VMON_LDO1 UV asserts FS0b only */
#define SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_SHIFT)
/* VMON_LDO1 UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_LDO1_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_SHIFT)
/* VMON_LDO1 OV asserts FS0b only */
#define SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_SHIFT)
/* VMON_LDO1 OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_LDO1_OV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_SHIFT)
/* VMON_CORE UV asserts FS0b only */
#define SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_SHIFT)
/* VMON_CORE UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_CORE_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_SHIFT)
/* VMON_CORE OV asserts FS0b only */
#define SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_SHIFT)
/* VMON_CORE OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_CORE_OV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_NO_EFFECT  (((uint16)0x0000U) << SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_SHIFT)
/* VMON_PRE UV asserts FS0b only */
#define SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_FS0B       (((uint16)0x0001U) << SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_SHIFT)
/* VMON_PRE UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_RSTB_FS0B  (((uint16)0x0002U) << SBC_FS26_FS_VMON_PRE_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_NO_EFFECT  (((uint16)0x0000U) << SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_SHIFT)
/* VMON_PRE OV asserts FS0b only */
#define SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_FS0B       (((uint16)0x0001U) << SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_SHIFT)
/* VMON_PRE OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_RSTB_FS0B  (((uint16)0x0002U) << SBC_FS26_FS_VMON_PRE_OV_FS_REACTION_SHIFT)

/******************************************************************************/
/* FS_I_OVUV_SAFE_REACTION2 - Type: RW                                        */
/******************************************************************************/

#define SBC_FS26_FS_I_OVUV_SAFE_REACTION2_ADDR    ((uint8)0x03U)
#define SBC_FS26_FS_I_OVUV_SAFE_REACTION2_DEFAULT ((uint16)0x9999U)

/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_TRK1 */
#define SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_MASK  ((uint16)0x0003U)
#define SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_SHIFT ((uint16)0x0000U)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_TRK1 */
#define SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_MASK  ((uint16)0x000CU)
#define SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_SHIFT ((uint16)0x0002U)
/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_TRK2 */
#define SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_MASK  ((uint16)0x0030U)
#define SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_SHIFT ((uint16)0x0004U)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_TRK2 */
#define SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_MASK  ((uint16)0x00C0U)
#define SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_SHIFT ((uint16)0x0006U)
/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_REF */
#define SBC_FS26_FS_VMON_REF_UV_FS_REACTION_MASK   ((uint16)0x0300U)
#define SBC_FS26_FS_VMON_REF_UV_FS_REACTION_SHIFT  ((uint16)0x0008U)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_REF */
#define SBC_FS26_FS_VMON_REF_OV_FS_REACTION_MASK   ((uint16)0x0C00U)
#define SBC_FS26_FS_VMON_REF_OV_FS_REACTION_SHIFT  ((uint16)0x000AU)
/* Reaction on RSTB or FAIL SAFE outputs in case of UV detection on VMON_EXT */
#define SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_MASK   ((uint16)0x3000U)
#define SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_SHIFT  ((uint16)0x000CU)
/* Reaction on RSTB or FAIL SAFE outputs in case of OV detection on VMON_EXT */
#define SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_MASK   ((uint16)0xC000U)
#define SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_SHIFT  ((uint16)0x000EU)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_SHIFT)
/* VMON_TRK1 UV asserts FS0b only */
#define SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_SHIFT)
/* VMON_TRK1 UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_TRK1_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_SHIFT)
/* VMON_TRK1 OV asserts FS0b only */
#define SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_SHIFT)
/* VMON_TRK1 OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_TRK1_OV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_SHIFT)
/* VMON_TRK2 UV asserts FS0b only */
#define SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_SHIFT)
/* VMON_TRK2 UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_TRK2_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_SHIFT)
/* VMON_TRK2 OV asserts FS0b only */
#define SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_SHIFT)
/* VMON_TRK2 OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_VMON_TRK2_OV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_REF_UV_FS_REACTION_NO_EFFECT  (((uint16)0x0000U) << SBC_FS26_FS_VMON_REF_UV_FS_REACTION_SHIFT)
/* VMON_REF UV asserts FS0b only */
#define SBC_FS26_FS_VMON_REF_UV_FS_REACTION_FS0B       (((uint16)0x0001U) << SBC_FS26_FS_VMON_REF_UV_FS_REACTION_SHIFT)
/* VMON_REF UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_REF_UV_FS_REACTION_RSTB_FS0B  (((uint16)0x0002U) << SBC_FS26_FS_VMON_REF_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_REF_OV_FS_REACTION_NO_EFFECT  (((uint16)0x0000U) << SBC_FS26_FS_VMON_REF_OV_FS_REACTION_SHIFT)
/* VMON_REF OV asserts FS0b only */
#define SBC_FS26_FS_VMON_REF_OV_FS_REACTION_FS0B       (((uint16)0x0001U) << SBC_FS26_FS_VMON_REF_OV_FS_REACTION_SHIFT)
/* VMON_REF OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_REF_OV_FS_REACTION_RSTB_FS0B  (((uint16)0x0002U) << SBC_FS26_FS_VMON_REF_OV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_NO_EFFECT  (((uint16)0x0000U) << SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_SHIFT)
/* VMON_EXT UV asserts FS0b only */
#define SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_FS0B       (((uint16)0x0001U) << SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_SHIFT)
/* VMON_EXT UV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_RSTB_FS0B  (((uint16)0x0002U) << SBC_FS26_FS_VMON_EXT_UV_FS_REACTION_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_NO_EFFECT  (((uint16)0x0000U) << SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_SHIFT)
/* VMON_EXT OV asserts FS0b only */
#define SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_FS0B       (((uint16)0x0001U) << SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_SHIFT)
/* VMON_EXT OV asserts RSTb and FS0b */
#define SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_RSTB_FS0B  (((uint16)0x0002U) << SBC_FS26_FS_VMON_EXT_OV_FS_REACTION_SHIFT)

/******************************************************************************/
/* FS_I_WD_CFG - Type: RW                                                     */
/******************************************************************************/

#define SBC_FS26_FS_I_WD_CFG_ADDR            ((uint8)0x05U)
#define SBC_FS26_FS_I_WD_CFG_DEFAULT         ((uint16)0x4200U)

/* Reflect the value of the Watchdog Error Counter */
#define SBC_FS26_FS_WD_ERR_CNT_MASK          ((uint16)0x000FU)
#define SBC_FS26_FS_WD_ERR_CNT_SHIFT         ((uint16)0x0000U)
/* Reflect the value of the Watchdog Refresh Counter */
#define SBC_FS26_FS_WD_RFR_CNT_MASK          ((uint16)0x0070U)
#define SBC_FS26_FS_WD_RFR_CNT_SHIFT         ((uint16)0x0004U)
/* Reaction on RSTB or FAIL SAFE output in case of BAD Watchdog (data or timing) */
#define SBC_FS26_FS_WD_FS_REACTION_MASK      ((uint16)0x0300U)
#define SBC_FS26_FS_WD_FS_REACTION_SHIFT     ((uint16)0x0008U)
/* Watchdog refresh counter configuration */
#define SBC_FS26_FS_WD_RFR_LIMIT_MASK        ((uint16)0x1800U)
#define SBC_FS26_FS_WD_RFR_LIMIT_SHIFT       ((uint16)0x000BU)
/* Watchdog error counter configuration */
#define SBC_FS26_FS_WD_ERR_LIMIT_MASK        ((uint16)0xC000U)
#define SBC_FS26_FS_WD_ERR_LIMIT_SHIFT       ((uint16)0x000EU)

/* 0 */
#define SBC_FS26_FS_WD_ERR_CNT_0             (((uint16)0x0000U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 1 */
#define SBC_FS26_FS_WD_ERR_CNT_1             (((uint16)0x0001U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 2 */
#define SBC_FS26_FS_WD_ERR_CNT_2             (((uint16)0x0002U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 3 */
#define SBC_FS26_FS_WD_ERR_CNT_3             (((uint16)0x0003U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 4 */
#define SBC_FS26_FS_WD_ERR_CNT_4             (((uint16)0x0004U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 5 */
#define SBC_FS26_FS_WD_ERR_CNT_5             (((uint16)0x0005U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 6 */
#define SBC_FS26_FS_WD_ERR_CNT_6             (((uint16)0x0006U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 7 */
#define SBC_FS26_FS_WD_ERR_CNT_7             (((uint16)0x0007U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 8 */
#define SBC_FS26_FS_WD_ERR_CNT_8             (((uint16)0x0008U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 9 */
#define SBC_FS26_FS_WD_ERR_CNT_9             (((uint16)0x0009U) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 10 */
#define SBC_FS26_FS_WD_ERR_CNT_10            (((uint16)0x000AU) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 11 */
#define SBC_FS26_FS_WD_ERR_CNT_11            (((uint16)0x000BU) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)
/* 12 */
#define SBC_FS26_FS_WD_ERR_CNT_12            (((uint16)0x000CU) << SBC_FS26_FS_WD_ERR_CNT_SHIFT)

/* 0 */
#define SBC_FS26_FS_WD_RFR_CNT_0             (((uint16)0x0000U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)
/* 1 */
#define SBC_FS26_FS_WD_RFR_CNT_1             (((uint16)0x0001U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)
/* 2 */
#define SBC_FS26_FS_WD_RFR_CNT_2             (((uint16)0x0002U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)
/* 3 */
#define SBC_FS26_FS_WD_RFR_CNT_3             (((uint16)0x0003U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)
/* 4 */
#define SBC_FS26_FS_WD_RFR_CNT_4             (((uint16)0x0004U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)
/* 5 */
#define SBC_FS26_FS_WD_RFR_CNT_5             (((uint16)0x0005U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)
/* 6 */
#define SBC_FS26_FS_WD_RFR_CNT_6             (((uint16)0x0006U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)
/* 7 */
#define SBC_FS26_FS_WD_RFR_CNT_7             (((uint16)0x0007U) << SBC_FS26_FS_WD_RFR_CNT_SHIFT)

/* No action on RSTb and FS0b */
#define SBC_FS26_FS_WD_FS_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_WD_FS_REACTION_SHIFT)
/* FS0b only is asserted low */
#define SBC_FS26_FS_WD_FS_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_WD_FS_REACTION_SHIFT)
/* RSTb and FS0b are asserted low */
#define SBC_FS26_FS_WD_FS_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_WD_FS_REACTION_SHIFT)

/* 6 */
#define SBC_FS26_FS_WD_RFR_LIMIT_6           (((uint16)0x0000U) << SBC_FS26_FS_WD_RFR_LIMIT_SHIFT)
/* 4 */
#define SBC_FS26_FS_WD_RFR_LIMIT_4           (((uint16)0x0001U) << SBC_FS26_FS_WD_RFR_LIMIT_SHIFT)
/* 2 */
#define SBC_FS26_FS_WD_RFR_LIMIT_2           (((uint16)0x0002U) << SBC_FS26_FS_WD_RFR_LIMIT_SHIFT)
/* 1 */
#define SBC_FS26_FS_WD_RFR_LIMIT_1           (((uint16)0x0003U) << SBC_FS26_FS_WD_RFR_LIMIT_SHIFT)

/* 8 */
#define SBC_FS26_FS_WD_ERR_LIMIT_8           (((uint16)0x0000U) << SBC_FS26_FS_WD_ERR_LIMIT_SHIFT)
/* 6 */
#define SBC_FS26_FS_WD_ERR_LIMIT_6           (((uint16)0x0001U) << SBC_FS26_FS_WD_ERR_LIMIT_SHIFT)
/* 4 */
#define SBC_FS26_FS_WD_ERR_LIMIT_4           (((uint16)0x0002U) << SBC_FS26_FS_WD_ERR_LIMIT_SHIFT)
/* 2 */
#define SBC_FS26_FS_WD_ERR_LIMIT_2           (((uint16)0x0003U) << SBC_FS26_FS_WD_ERR_LIMIT_SHIFT)

/******************************************************************************/
/* FS_I_SAFE_INPUTS - Type: RW                                                */
/******************************************************************************/

#define SBC_FS26_FS_I_SAFE_INPUTS_ADDR       ((uint8)0x07U)
#define SBC_FS26_FS_I_SAFE_INPUTS_DEFAULT    ((uint16)0x238DU)

/* FCCU pin filtering time settings */
#define SBC_FS26_FS_FCCU12_FILT_MASK          ((uint16)0x0003U)
#define SBC_FS26_FS_FCCU12_FILT_SHIFT         ((uint16)0x0000U)
/* Reaction on RSTb or Fail Safe output in case of fault detection on ERRMON */
#define SBC_FS26_FS_ERRMON_FS_REACTION_MASK   ((uint16)0x0004U)
#define SBC_FS26_FS_ERRMON_FS_REACTION_SHIFT  ((uint16)0x0002U)
/* Acknowledge timing following a fault detection on ERRMON */
#define SBC_FS26_FS_ERRMON_ACK_TIME_MASK      ((uint16)0x0018U)
#define SBC_FS26_FS_ERRMON_ACK_TIME_SHIFT     ((uint16)0x0003U)
/* ERRMON Fault Polarity */
#define SBC_FS26_FS_ERRMON_FLT_POLARITY_MASK  ((uint16)0x0020U)
#define SBC_FS26_FS_ERRMON_FLT_POLARITY_SHIFT ((uint16)0x0005U)
/* WAKE2 Low Power mode request polarity */
#define SBC_FS26_FS_WAKE2_LP_POLARITY_MASK    ((uint16)0x0040U)
#define SBC_FS26_FS_WAKE2_LP_POLARITY_SHIFT   ((uint16)0x0006U)
/* Reaction on RSTB or FAIL SAFE output in case of fault detection on FCCU2 */
#define SBC_FS26_FS_FCCU2_FS_REACTION_MASK    ((uint16)0x0080U)
#define SBC_FS26_FS_FCCU2_FS_REACTION_SHIFT   ((uint16)0x0007U)
/* Reaction on RSTB or FAIL SAFE output in case of fault detection on FCCU1 */
#define SBC_FS26_FS_FCCU1_FS_REACTION_MASK    ((uint16)0x0100U)
#define SBC_FS26_FS_FCCU1_FS_REACTION_SHIFT   ((uint16)0x0008U)
/* Reaction on RSTB or FAIL SAFE output in case of fault detection on FCCU12 */
#define SBC_FS26_FS_FCCU12_FS_REACTION_MASK   ((uint16)0x0200U)
#define SBC_FS26_FS_FCCU12_FS_REACTION_SHIFT  ((uint16)0x0009U)
/* FCCU2 fault polarity */
#define SBC_FS26_FS_FCCU2_FLT_POL_MASK        ((uint16)0x0400U)
#define SBC_FS26_FS_FCCU2_FLT_POL_SHIFT       ((uint16)0x000AU)
/* FCCU1 fault polarity */
#define SBC_FS26_FS_FCCU1_FLT_POL_MASK        ((uint16)0x0800U)
#define SBC_FS26_FS_FCCU1_FLT_POL_SHIFT       ((uint16)0x000BU)
/* FCCU12 fault polarity */
#define SBC_FS26_FS_FCCU12_FLT_POL_MASK       ((uint16)0x1000U)
#define SBC_FS26_FS_FCCU12_FLT_POL_SHIFT      ((uint16)0x000CU)
/* FCCU monitoring configuration */
#define SBC_FS26_FS_FCCU_CFG_MASK             ((uint16)0xE000U)
#define SBC_FS26_FS_FCCU_CFG_SHIFT            ((uint16)0x000DU)

/* 3us */
#define SBC_FS26_FS_FCCU12_FILT_3US          (((uint16)0x0000U) << SBC_FS26_FS_FCCU12_FILT_SHIFT)
/* 6us */
#define SBC_FS26_FS_FCCU12_FILT_6US          (((uint16)0x0001U) << SBC_FS26_FS_FCCU12_FILT_SHIFT)
/* 10us */
#define SBC_FS26_FS_FCCU12_FILT_10US         (((uint16)0x0002U) << SBC_FS26_FS_FCCU12_FILT_SHIFT)
/* 20us */
#define SBC_FS26_FS_FCCU12_FILT_20US         (((uint16)0x0003U) << SBC_FS26_FS_FCCU12_FILT_SHIFT)

/* FS0b only is asserted low in case of fault detection on ERMRON */
#define SBC_FS26_FS_ERRMON_FS_REACTION_FS0B      (((uint16)0x0000U) << SBC_FS26_FS_ERRMON_FS_REACTION_SHIFT)
/* RSTb and FS0b only is asserted low in case of fault detected on ERRMON */
#define SBC_FS26_FS_ERRMON_FS_REACTION_RSTB_FS0B (((uint16)0x0001U) << SBC_FS26_FS_ERRMON_FS_REACTION_SHIFT)

/* 1 ms */
#define SBC_FS26_FS_ERRMON_ACK_TIME_1MS      (((uint16)0x0000U) << SBC_FS26_FS_ERRMON_ACK_TIME_SHIFT)
/* 8 ms */
#define SBC_FS26_FS_ERRMON_ACK_TIME_8MS      (((uint16)0x0001U) << SBC_FS26_FS_ERRMON_ACK_TIME_SHIFT)
/* 16 ms */
#define SBC_FS26_FS_ERRMON_ACK_TIME_16MS     (((uint16)0x0002U) << SBC_FS26_FS_ERRMON_ACK_TIME_SHIFT)
/* 32 ms */
#define SBC_FS26_FS_ERRMON_ACK_TIME_32MS     (((uint16)0x0003U) << SBC_FS26_FS_ERRMON_ACK_TIME_SHIFT)

/* Low level is a fault after a negative edge transition */
#define SBC_FS26_FS_ERRMON_FLT_POLARITY_LOW  (((uint16)0x0000U) << SBC_FS26_FS_ERRMON_FLT_POLARITY_SHIFT)
/* High level is a fault after a positive edge transition */
#define SBC_FS26_FS_ERRMON_FLT_POLARITY_HIGH (((uint16)0x0001U) << SBC_FS26_FS_ERRMON_FLT_POLARITY_SHIFT)

/* Go to LP modes when WAKE2 goes low */
#define SBC_FS26_FS_WAKE2_LP_POLARITY_LOW    (((uint16)0x0000U) << SBC_FS26_FS_WAKE2_LP_POLARITY_SHIFT)
/* Go to LP modes when WAKE2 goes high */
#define SBC_FS26_FS_WAKE2_LP_POLARITY_HIGH   (((uint16)0x0001U) << SBC_FS26_FS_WAKE2_LP_POLARITY_SHIFT)

/* FS0b only is asserted low in case of fault on FCCU2 */
#define SBC_FS26_FS_FCCU2_FS_REACTION_FS0B      (((uint16)0x0000U) << SBC_FS26_FS_FCCU2_FS_REACTION_SHIFT)
/* RSTB and FS0b only is asserted low in case of fault on FCCU2 */
#define SBC_FS26_FS_FCCU2_FS_REACTION_RSTB_FS0B (((uint16)0x0001U) << SBC_FS26_FS_FCCU2_FS_REACTION_SHIFT)

/* FS0b only is asserted low in case of fault on FCCU1 */
#define SBC_FS26_FS_FCCU1_FS_REACTION_FS0B      (((uint16)0x0000U) << SBC_FS26_FS_FCCU1_FS_REACTION_SHIFT)
/* RSTB and FS0b only is asserted low in case of fault on FCCU1 */
#define SBC_FS26_FS_FCCU1_FS_REACTION_RSTB_FS0B (((uint16)0x0001U) << SBC_FS26_FS_FCCU1_FS_REACTION_SHIFT)

/* FS0b only is asserted low in case of fault on FCCU1 and FCCU2 */
#define SBC_FS26_FS_FCCU12_FS_REACTION_FS0B      (((uint16)0x0000U) << SBC_FS26_FS_FCCU12_FS_REACTION_SHIFT)
/* RSTB and FS0b only is asserted low in case of fault on FCCU1 and FCCU2 */
#define SBC_FS26_FS_FCCU12_FS_REACTION_RSTB_FS0B (((uint16)0x0001U) << SBC_FS26_FS_FCCU12_FS_REACTION_SHIFT)

/* Low level is a fault */
#define SBC_FS26_FS_FCCU2_FLT_POL_LOW        (((uint16)0x0000U) << SBC_FS26_FS_FCCU2_FLT_POL_SHIFT)
/* High level is a fault */
#define SBC_FS26_FS_FCCU2_FLT_POL_HIGH       (((uint16)0x0001U) << SBC_FS26_FS_FCCU2_FLT_POL_SHIFT)

/* Low level is a fault */
#define SBC_FS26_FS_FCCU1_FLT_POL_LOW        (((uint16)0x0000U) << SBC_FS26_FS_FCCU1_FLT_POL_SHIFT)
/* High level is a fault */
#define SBC_FS26_FS_FCCU1_FLT_POL_HIGH       (((uint16)0x0001U) << SBC_FS26_FS_FCCU1_FLT_POL_SHIFT)

/* FCCU1=0 or FCCU2=1 level is a fault */
#define SBC_FS26_FS_FCCU12_FLT_POL_0_1       (((uint16)0x0000U) << SBC_FS26_FS_FCCU12_FLT_POL_SHIFT)
/* FCCU1=1 or FCCU2=0 level is a fault */
#define SBC_FS26_FS_FCCU12_FLT_POL_1_0       (((uint16)0x0001U) << SBC_FS26_FS_FCCU12_FLT_POL_SHIFT)

/* No monitoring */
#define SBC_FS26_FS_FCCU_CFG_NO              (((uint16)0x0000U) << SBC_FS26_FS_FCCU_CFG_SHIFT)
/* FCCU1 and FCCU2 inputs monitoring activated by pair (Bi-Stable protocol) */
#define SBC_FS26_FS_FCCU_CFG_PAIR            (((uint16)0x0001U) << SBC_FS26_FS_FCCU_CFG_SHIFT)
/* FCCU1 or FCCU2 single input monitoring activated */
#define SBC_FS26_FS_FCCU_CFG_SINGLE          (((uint16)0x0002U) << SBC_FS26_FS_FCCU_CFG_SHIFT)
/* FCCU1 input monitoring only, FCCU2 input not used */
#define SBC_FS26_FS_FCCU_CFG_FCCU1           (((uint16)0x0003U) << SBC_FS26_FS_FCCU_CFG_SHIFT)
/* FCCU2 input monitoring only, FCCU1 input not used */
#define SBC_FS26_FS_FCCU_CFG_FCCU2           (((uint16)0x0004U) << SBC_FS26_FS_FCCU_CFG_SHIFT)
/* FCCU1 or FCCU2 single input PWM monitoring activated */
#define SBC_FS26_FS_FCCU_CFG_SINGLE_PWM      (((uint16)0x0005U) << SBC_FS26_FS_FCCU_CFG_SHIFT)
/* FCCU1 input PWM monitoring only, FCCU1 input level monitoring */
#define SBC_FS26_FS_FCCU_CFG_FCCU1_PWM       (((uint16)0x0006U) << SBC_FS26_FS_FCCU_CFG_SHIFT)
/* FCCU2 input PWM monitoring only, FCCU2 input level monitoring */
#define SBC_FS26_FS_FCCU_CFG_FCCU2_PWM       (((uint16)0x0007U) << SBC_FS26_FS_FCCU_CFG_SHIFT)

/******************************************************************************/
/* FS_I_FSSM - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_FS_I_FSSM_ADDR              ((uint8)0x09U)
#define SBC_FS26_FS_I_FSSM_DEFAULT           ((uint16)0x50C1U)

/* Reflect the value of the Fault Error Counter */
#define SBC_FS26_FS_FLT_ERR_CNT_MASK         ((uint16)0x000FU)
#define SBC_FS26_FS_FLT_ERR_CNT_SHIFT        ((uint16)0x0000U)
/* Disable 8s RSTb timer */
#define SBC_FS26_FS_DIS8S_MASK               ((uint16)0x0010U)
#define SBC_FS26_FS_DIS8S_SHIFT              ((uint16)0x0004U)
/* Disable CLK Monitoring */
#define SBC_FS26_FS_CLK_MON_DIS_MASK         ((uint16)0x0020U)
#define SBC_FS26_FS_CLK_MON_DIS_SHIFT        ((uint16)0x0005U)
/* Assert RSTb in case a short to high is detected on FS1b */
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS1B_MASK  ((uint16)0x0040U)
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS1B_SHIFT ((uint16)0x0006U)
/* Assert RSTB in case a short to high is detected on FS0b */
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS0B_MASK  ((uint16)0x0080U)
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS0B_SHIFT ((uint16)0x0007U)
/* Reset duration configuration */
#define SBC_FS26_FS_RSTB_DUR_MASK            ((uint16)0x0200U)
#define SBC_FS26_FS_RSTB_DUR_SHIFT           ((uint16)0x0009U)
/* Configure the RSTB and FS0b behavior when fault error counter is higher than/equals intermediate value */
#define SBC_FS26_FS_FLT_ERR_REACTION_MASK    ((uint16)0x1800U)
#define SBC_FS26_FS_FLT_ERR_REACTION_SHIFT   ((uint16)0x000BU)
/* Configure the maximum level of the fault counter */
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_MASK   ((uint16)0xC000U)
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT  ((uint16)0x000EU)

/* 0 */
#define SBC_FS26_FS_FLT_ERR_CNT_0            (((uint16)0x0000U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 1 */
#define SBC_FS26_FS_FLT_ERR_CNT_1            (((uint16)0x0001U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 2 */
#define SBC_FS26_FS_FLT_ERR_CNT_2            (((uint16)0x0002U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 3 */
#define SBC_FS26_FS_FLT_ERR_CNT_3            (((uint16)0x0003U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 4 */
#define SBC_FS26_FS_FLT_ERR_CNT_4            (((uint16)0x0004U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 5 */
#define SBC_FS26_FS_FLT_ERR_CNT_5            (((uint16)0x0005U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 6 */
#define SBC_FS26_FS_FLT_ERR_CNT_6            (((uint16)0x0006U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 7 */
#define SBC_FS26_FS_FLT_ERR_CNT_7            (((uint16)0x0007U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 8 */
#define SBC_FS26_FS_FLT_ERR_CNT_8            (((uint16)0x0008U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 9 */
#define SBC_FS26_FS_FLT_ERR_CNT_9            (((uint16)0x0009U) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 10 */
#define SBC_FS26_FS_FLT_ERR_CNT_10           (((uint16)0x000AU) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 11 */
#define SBC_FS26_FS_FLT_ERR_CNT_11           (((uint16)0x000BU) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)
/* 12 */
#define SBC_FS26_FS_FLT_ERR_CNT_12           (((uint16)0x000CU) << SBC_FS26_FS_FLT_ERR_CNT_SHIFT)

/* RSTb LOW 8s Counter enabled */
#define SBC_FS26_FS_DIS8S_ENABLED            (((uint16)0x0000U) << SBC_FS26_FS_DIS8S_SHIFT)
/* RSTb LOW 8s Counter disabled */
#define SBC_FS26_FS_DIS8S_DISABLED           (((uint16)0x0001U) << SBC_FS26_FS_DIS8S_SHIFT)

/* CLK Monitoring active */
#define SBC_FS26_FS_CLK_MON_DIS_ACTIVE       (((uint16)0x0000U) << SBC_FS26_FS_CLK_MON_DIS_SHIFT)
/* CLK Monitoring disabled */
#define SBC_FS26_FS_CLK_MON_DIS_DISABLED     (((uint16)0x0001U) << SBC_FS26_FS_CLK_MON_DIS_SHIFT)

/* No assertion of the RSTb */
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS1B_NO   (((uint16)0x0000U) << SBC_FS26_FS_BACKUP_SAFETY_PATH_FS1B_SHIFT)
/* RSTb assertion */
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS1B_RSTB (((uint16)0x0001U) << SBC_FS26_FS_BACKUP_SAFETY_PATH_FS1B_SHIFT)

/* No assertion of the RSTb */
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS0B_NO   (((uint16)0x0000U) << SBC_FS26_FS_BACKUP_SAFETY_PATH_FS0B_SHIFT)
/* RSTb assertion */
#define SBC_FS26_FS_BACKUP_SAFETY_PATH_FS0B_RSTB (((uint16)0x0001U) << SBC_FS26_FS_BACKUP_SAFETY_PATH_FS0B_SHIFT)

/* 10 ms */
#define SBC_FS26_FS_RSTB_DUR_10MS            (((uint16)0x0000U) << SBC_FS26_FS_RSTB_DUR_SHIFT)
/* 1 ms */
#define SBC_FS26_FS_RSTB_DUR_1MS             (((uint16)0x0001U) << SBC_FS26_FS_RSTB_DUR_SHIFT)

/* No effect on RSTb and FS0b */
#define SBC_FS26_FS_FLT_ERR_REACTION_NO_EFFECT (((uint16)0x0000U) << SBC_FS26_FS_FLT_ERR_REACTION_SHIFT)
/* FS0b is asserted low if FLTERRCNT is higher than/equals intermediate value */
#define SBC_FS26_FS_FLT_ERR_REACTION_FS0B      (((uint16)0x0001U) << SBC_FS26_FS_FLT_ERR_REACTION_SHIFT)
/* RSTb and FS0b are asserted low if FLTERRCNT is higher than/equals intermediate value */
#define SBC_FS26_FS_FLT_ERR_REACTION_RSTB_FS0B (((uint16)0x0002U) << SBC_FS26_FS_FLT_ERR_REACTION_SHIFT)

/* Max Value = 2 */
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_2      (((uint16)0x0000U) << SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT)
/* Max Value = 6 */
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_6      (((uint16)0x0001U) << SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT)
/* Max Value = 8 */
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_8      (((uint16)0x0002U) << SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT)
/* Max Value = 12 */
#define SBC_FS26_FS_FLT_ERR_CNT_LIMIT_12     (((uint16)0x0003U) << SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT)

/******************************************************************************/
/* FS_WDW_DURATION - Type: RW                                                 */
/******************************************************************************/

#define SBC_FS26_FS_WDW_DURATION_ADDR        ((uint8)0x0BU)
#define SBC_FS26_FS_WDW_DURATION_DEFAULT     ((uint16)0x0000U)

/* Watchdog window period configuration */
#define SBC_FS26_FS_WDW_RECOVERY_MASK        ((uint16)0x000FU)
#define SBC_FS26_FS_WDW_RECOVERY_SHIFT       ((uint16)0x0000U)
/* Watchdog window Duty cycle */
#define SBC_FS26_FS_WDW_DC_MASK              ((uint16)0x01C0U)
#define SBC_FS26_FS_WDW_DC_SHIFT             ((uint16)0x0006U)
/* Watchdog window period configuration */
#define SBC_FS26_FS_WDW_PERIOD_MASK          ((uint16)0xF000U)
#define SBC_FS26_FS_WDW_PERIOD_SHIFT         ((uint16)0x000CU)

/* Disabled (infinite open window) */
#define SBC_FS26_FS_WDW_RECOVERY_INFINITE    (((uint16)0x0000U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 1 ms */
#define SBC_FS26_FS_WDW_RECOVERY_1MS         (((uint16)0x0001U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 2 ms */
#define SBC_FS26_FS_WDW_RECOVERY_2MS         (((uint16)0x0002U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 3 ms */
#define SBC_FS26_FS_WDW_RECOVERY_3MS         (((uint16)0x0003U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 4 ms */
#define SBC_FS26_FS_WDW_RECOVERY_4MS         (((uint16)0x0004U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 6 ms */
#define SBC_FS26_FS_WDW_RECOVERY_6MS         (((uint16)0x0005U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 8 ms */
#define SBC_FS26_FS_WDW_RECOVERY_8MS         (((uint16)0x0006U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 12 ms */
#define SBC_FS26_FS_WDW_RECOVERY_12MS        (((uint16)0x0007U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 16 ms */
#define SBC_FS26_FS_WDW_RECOVERY_16MS        (((uint16)0x0008U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 24 ms */
#define SBC_FS26_FS_WDW_RECOVERY_24MS        (((uint16)0x0009U) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 32 ms */
#define SBC_FS26_FS_WDW_RECOVERY_32MS        (((uint16)0x000AU) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 64 ms */
#define SBC_FS26_FS_WDW_RECOVERY_64MS        (((uint16)0x000BU) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 128 ms */
#define SBC_FS26_FS_WDW_RECOVERY_128MS       (((uint16)0x000CU) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 256 ms */
#define SBC_FS26_FS_WDW_RECOVERY_256MS       (((uint16)0x000DU) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 512 ms */
#define SBC_FS26_FS_WDW_RECOVERY_512MS       (((uint16)0x000EU) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)
/* 1024 ms */
#define SBC_FS26_FS_WDW_RECOVERY_1024MS      (((uint16)0x000FU) << SBC_FS26_FS_WDW_RECOVERY_SHIFT)

/* Closed Window : 31.25% / Open Window : 68.75% */
#define SBC_FS26_FS_WDW_DC_31C_68O           (((uint16)0x0000U) << SBC_FS26_FS_WDW_DC_SHIFT)
/* Closed Window : 37.50% / Open Window : 62.50% */
#define SBC_FS26_FS_WDW_DC_37C_62O           (((uint16)0x0001U) << SBC_FS26_FS_WDW_DC_SHIFT)
/* Closed Window : 50% / Open Window : 50% */
#define SBC_FS26_FS_WDW_DC_50C_50O           (((uint16)0x0002U) << SBC_FS26_FS_WDW_DC_SHIFT)
/* Closed Window : 62.50% / Open Window : 37.50% */
#define SBC_FS26_FS_WDW_DC_62C_37O           (((uint16)0x0003U) << SBC_FS26_FS_WDW_DC_SHIFT)
/* Closed Window : 68.75% / Open Window : 31.25% */
#define SBC_FS26_FS_WDW_DC_68C_31O           (((uint16)0x0004U) << SBC_FS26_FS_WDW_DC_SHIFT)
/* Closed Window : 75% / Open Window : 25% */
#define SBC_FS26_FS_WDW_DC_75C_25O           (((uint16)0x0005U) << SBC_FS26_FS_WDW_DC_SHIFT)
/* Closed Window : 81.25% / Open Window : 18.75% */
#define SBC_FS26_FS_WDW_DC_81C_18O           (((uint16)0x0006U) << SBC_FS26_FS_WDW_DC_SHIFT)

/* Disabled (infinite open window) */
#define SBC_FS26_FS_WDW_PERIOD_INFINITE      (((uint16)0x0000U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 1 ms */
#define SBC_FS26_FS_WDW_PERIOD_1MS           (((uint16)0x0001U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 2 ms */
#define SBC_FS26_FS_WDW_PERIOD_2MS           (((uint16)0x0002U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 3 ms */
#define SBC_FS26_FS_WDW_PERIOD_3MS           (((uint16)0x0003U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 4 ms */
#define SBC_FS26_FS_WDW_PERIOD_4MS           (((uint16)0x0004U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 6 ms */
#define SBC_FS26_FS_WDW_PERIOD_6MS           (((uint16)0x0005U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 8 ms */
#define SBC_FS26_FS_WDW_PERIOD_8MS           (((uint16)0x0006U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 12 ms */
#define SBC_FS26_FS_WDW_PERIOD_12MS          (((uint16)0x0007U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 16 ms */
#define SBC_FS26_FS_WDW_PERIOD_16MS          (((uint16)0x0008U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 24 ms */
#define SBC_FS26_FS_WDW_PERIOD_24MS          (((uint16)0x0009U) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 32 ms */
#define SBC_FS26_FS_WDW_PERIOD_32MS          (((uint16)0x000AU) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 64 ms */
#define SBC_FS26_FS_WDW_PERIOD_64MS          (((uint16)0x000BU) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 128 ms */
#define SBC_FS26_FS_WDW_PERIOD_128MS         (((uint16)0x000CU) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 256 ms */
#define SBC_FS26_FS_WDW_PERIOD_256MS         (((uint16)0x000DU) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 512 ms */
#define SBC_FS26_FS_WDW_PERIOD_512MS         (((uint16)0x000EU) << SBC_FS26_FS_WDW_PERIOD_SHIFT)
/* 1024 ms */
#define SBC_FS26_FS_WDW_PERIOD_1024MS        (((uint16)0x000FU) << SBC_FS26_FS_WDW_PERIOD_SHIFT)

/******************************************************************************/
/* FS_WD_ANSWER - Type: RW                                                    */
/******************************************************************************/

#define SBC_FS26_FS_WD_ANSWER_ADDR           ((uint8)0x0DU)
#define SBC_FS26_FS_WD_ANSWER_DEFAULT        ((uint16)0x0000U)

/* Watchdog answer from MCU. 16 bits watchdog answer needs to be written here. */
#define SBC_FS26_FS_WD_ANSWER_MASK           ((uint16)0xFFFFU)
#define SBC_FS26_FS_WD_ANSWER_SHIFT          ((uint16)0x0000U)

/******************************************************************************/
/* FS_WD_TOKEN - Type: RW                                                     */
/******************************************************************************/

#define SBC_FS26_FS_WD_TOKEN_ADDR            ((uint8)0x0EU)
#define SBC_FS26_FS_WD_TOKEN_DEFAULT         ((uint16)0x5AB2U)

/* WD Token code. Token value can be written by the MCU here. Default value is 0x5AB2. */
#define SBC_FS26_FS_WD_TOKEN_MASK            ((uint16)0xFFFFU)
#define SBC_FS26_FS_WD_TOKEN_SHIFT           ((uint16)0x0000U)

/******************************************************************************/
/* FS_ABIST_ON_DEMAND - Type: RW                                              */
/******************************************************************************/

#define SBC_FS26_FS_ABIST_ON_DEMAND_ADDR     ((uint8)0x0FU)
#define SBC_FS26_FS_ABIST_ON_DEMAND_DEFAULT  ((uint16)0x0000U)

/* Request ABIST on VMON_PRE */
#define SBC_FS26_FS_ABIST2_VPRE_MASK         ((uint16)0x0001U)
#define SBC_FS26_FS_ABIST2_VPRE_SHIFT        ((uint16)0x0000U)
/* Request ABIST on VMON_CORE */
#define SBC_FS26_FS_ABIST2_CORE_MASK         ((uint16)0x0002U)
#define SBC_FS26_FS_ABIST2_CORE_SHIFT        ((uint16)0x0001U)
/* Request ABIST on VMON_LDO1 */
#define SBC_FS26_FS_ABIST2_LDO1_MASK         ((uint16)0x0004U)
#define SBC_FS26_FS_ABIST2_LDO1_SHIFT        ((uint16)0x0002U)
/* Request ABIST on VMON_LDO2 */
#define SBC_FS26_FS_ABIST2_LDO2_MASK         ((uint16)0x0008U)
#define SBC_FS26_FS_ABIST2_LDO2_SHIFT        ((uint16)0x0003U)
/* Request ABIST on VMON_TRK1 */
#define SBC_FS26_FS_ABIST2_TRK1_MASK         ((uint16)0x0010U)
#define SBC_FS26_FS_ABIST2_TRK1_SHIFT        ((uint16)0x0004U)
/* Request ABIST on VMON_TRK2 */
#define SBC_FS26_FS_ABIST2_TRK2_MASK         ((uint16)0x0020U)
#define SBC_FS26_FS_ABIST2_TRK2_SHIFT        ((uint16)0x0005U)
/* Request ABIST on VMON_REF */
#define SBC_FS26_FS_ABIST2_REF_MASK          ((uint16)0x0040U)
#define SBC_FS26_FS_ABIST2_REF_SHIFT         ((uint16)0x0006U)
/* Request ABIST on VMON_EXT */
#define SBC_FS26_FS_ABIST2_EXT_MASK          ((uint16)0x0080U)
#define SBC_FS26_FS_ABIST2_EXT_SHIFT         ((uint16)0x0007U)
/* Launch ABIST on selected VMONs */
#define SBC_FS26_FS_LAUNCH_ABIST2_MASK       ((uint16)0x8000U)
#define SBC_FS26_FS_LAUNCH_ABIST2_SHIFT      ((uint16)0x000FU)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_VPRE_NO_ABIST     (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_VPRE_SHIFT)
/* ABIST on VMON_PRE Requested */
#define SBC_FS26_FS_ABIST2_VPRE_ABIST        (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_VPRE_SHIFT)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_CORE_NO_ABIST     (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_CORE_SHIFT)
/* ABIST on VMON_CORE Requested */
#define SBC_FS26_FS_ABIST2_CORE_ABIST        (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_CORE_SHIFT)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_LDO1_NO_ABIST     (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_LDO1_SHIFT)
/* ABIST on VMON_LDO1 Requested */
#define SBC_FS26_FS_ABIST2_LDO1_ABIST        (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_LDO1_SHIFT)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_LDO2_NO_ABIST     (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_LDO2_SHIFT)
/* ABIST on VMON_LDO2 Requested */
#define SBC_FS26_FS_ABIST2_LDO2_ABIST        (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_LDO2_SHIFT)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_TRK1_NO_ABIST     (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_TRK1_SHIFT)
/* ABIST on VMON_TRK1 Requested */
#define SBC_FS26_FS_ABIST2_TRK1_ABIST        (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_TRK1_SHIFT)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_TRK2_NO_ABIST     (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_TRK2_SHIFT)
/* ABIST on VMON_TRK2 Requested */
#define SBC_FS26_FS_ABIST2_TRK2_ABIST        (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_TRK2_SHIFT)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_REF_NO_ABIST      (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_REF_SHIFT)
/* ABIST on VMON_REF Requested */
#define SBC_FS26_FS_ABIST2_REF_ABIST         (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_REF_SHIFT)

/* No ABIST */
#define SBC_FS26_FS_ABIST2_EXT_NO_ABIST      (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_EXT_SHIFT)
/* ABIST on VMON_EXT Requested */
#define SBC_FS26_FS_ABIST2_EXT_ABIST         (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_EXT_SHIFT)

/* No action */
#define SBC_FS26_FS_LAUNCH_ABIST2_NO_ABIST   (((uint16)0x0000U) << SBC_FS26_FS_LAUNCH_ABIST2_SHIFT)
/* ABIST launched */
#define SBC_FS26_FS_LAUNCH_ABIST2_ABIST      (((uint16)0x0001U) << SBC_FS26_FS_LAUNCH_ABIST2_SHIFT)

/******************************************************************************/
/* FS_OVUV_REG_STATUS - Type: RW                                              */
/******************************************************************************/

#define SBC_FS26_FS_OVUV_REG_STATUS_ADDR     ((uint8)0x10U)
#define SBC_FS26_FS_OVUV_REG_STATUS_DEFAULT  ((uint16)0x0000U)

/* Undervoltage Monitoring on VMON_EXT */
#define SBC_FS26_FS_EXT_UV_MASK              ((uint16)0x0001U)
#define SBC_FS26_FS_EXT_UV_SHIFT             ((uint16)0x0000U)
/* Overvoltage Monitoring on VMON_EXT */
#define SBC_FS26_FS_EXT_OV_MASK              ((uint16)0x0002U)
#define SBC_FS26_FS_EXT_OV_SHIFT             ((uint16)0x0001U)
/* Undervoltage Monitoring on VMON_REF */
#define SBC_FS26_FS_REF_UV_MASK              ((uint16)0x0004U)
#define SBC_FS26_FS_REF_UV_SHIFT             ((uint16)0x0002U)
/* Overvoltage Monitoring on VMON_REF */
#define SBC_FS26_FS_REF_OV_MASK              ((uint16)0x0008U)
#define SBC_FS26_FS_REF_OV_SHIFT             ((uint16)0x0003U)
/* Undervoltage Monitoring on TRK2 */
#define SBC_FS26_FS_TRK2_UV_MASK             ((uint16)0x0010U)
#define SBC_FS26_FS_TRK2_UV_SHIFT            ((uint16)0x0004U)
/* Overvoltage Monitoring on TRK2 */
#define SBC_FS26_FS_TRK2_OV_MASK             ((uint16)0x0020U)
#define SBC_FS26_FS_TRK2_OV_SHIFT            ((uint16)0x0005U)
/* Undervoltage Monitoring on TRK1 */
#define SBC_FS26_FS_TRK1_UV_MASK             ((uint16)0x0040U)
#define SBC_FS26_FS_TRK1_UV_SHIFT            ((uint16)0x0006U)
/* Overvoltage Monitoring on TRK1 */
#define SBC_FS26_FS_TRK1_OV_MASK             ((uint16)0x0080U)
#define SBC_FS26_FS_TRK1_OV_SHIFT            ((uint16)0x0007U)
/* Undervoltage Monitoring on LDO2 */
#define SBC_FS26_FS_LDO2_UV_MASK             ((uint16)0x0100U)
#define SBC_FS26_FS_LDO2_UV_SHIFT            ((uint16)0x0008U)
/* Overvoltage Monitoring on LDO2 */
#define SBC_FS26_FS_LDO2_OV_MASK             ((uint16)0x0200U)
#define SBC_FS26_FS_LDO2_OV_SHIFT            ((uint16)0x0009U)
/* Undervoltage Monitoring on LDO1 */
#define SBC_FS26_FS_LDO1_UV_MASK             ((uint16)0x0400U)
#define SBC_FS26_FS_LDO1_UV_SHIFT            ((uint16)0x000AU)
/* Overvoltage Monitoring on LDO1 */
#define SBC_FS26_FS_LDO1_OV_MASK             ((uint16)0x0800U)
#define SBC_FS26_FS_LDO1_OV_SHIFT            ((uint16)0x000BU)
/* Undervoltage Monitoring on VCORE */
#define SBC_FS26_FS_CORE_UV_MASK             ((uint16)0x1000U)
#define SBC_FS26_FS_CORE_UV_SHIFT            ((uint16)0x000CU)
/* Overvoltage Monitoring on VCORE */
#define SBC_FS26_FS_CORE_OV_MASK             ((uint16)0x2000U)
#define SBC_FS26_FS_CORE_OV_SHIFT            ((uint16)0x000DU)
/* Undervoltage Monitoring on VPRE */
#define SBC_FS26_FS_VPRE_UV_MASK             ((uint16)0x4000U)
#define SBC_FS26_FS_VPRE_UV_SHIFT            ((uint16)0x000EU)
/* Overvoltage Monitoring on VPRE */
#define SBC_FS26_FS_VPRE_OV_MASK             ((uint16)0x8000U)
#define SBC_FS26_FS_VPRE_OV_SHIFT            ((uint16)0x000FU)

/* No Undervoltage */
#define SBC_FS26_FS_EXT_UV_NO_EVENT          (((uint16)0x0000U) << SBC_FS26_FS_EXT_UV_SHIFT)
/* Undervoltage Reported on VMON_EXT */
#define SBC_FS26_FS_EXT_UV_EVENT             (((uint16)0x0001U) << SBC_FS26_FS_EXT_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_EXT_OV_NO_EVENT          (((uint16)0x0000U) << SBC_FS26_FS_EXT_OV_SHIFT)
/* Overvoltage Reported on VMON_EXT */
#define SBC_FS26_FS_EXT_OV_EVENT             (((uint16)0x0001U) << SBC_FS26_FS_EXT_OV_SHIFT)

/* No Undervoltage */
#define SBC_FS26_FS_REF_UV_NO_EVENT          (((uint16)0x0000U) << SBC_FS26_FS_REF_UV_SHIFT)
/* Undervoltage Reported on VMON_REF */
#define SBC_FS26_FS_REF_UV_EVENT             (((uint16)0x0001U) << SBC_FS26_FS_REF_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_REF_OV_NO_EVENT          (((uint16)0x0000U) << SBC_FS26_FS_REF_OV_SHIFT)
/* Overvoltage Reported on VMON_REF */
#define SBC_FS26_FS_REF_OV_EVENT             (((uint16)0x0001U) << SBC_FS26_FS_REF_OV_SHIFT)

/* No Undervoltage */
#define SBC_FS26_FS_TRK2_UV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_TRK2_UV_SHIFT)
/* Undervoltage Reported on TRK2 */
#define SBC_FS26_FS_TRK2_UV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_TRK2_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_TRK2_OV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_TRK2_OV_SHIFT)
/* Overvoltage Reported on TRK2 */
#define SBC_FS26_FS_TRK2_OV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_TRK2_OV_SHIFT)

/* No Undervoltage */
#define SBC_FS26_FS_TRK1_UV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_TRK1_UV_SHIFT)
/* Undervoltage Reported on TRK1 */
#define SBC_FS26_FS_TRK1_UV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_TRK1_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_TRK1_OV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_TRK1_OV_SHIFT)
/* Overvoltage Reported on TRK1 */
#define SBC_FS26_FS_TRK1_OV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_TRK1_OV_SHIFT)

/* No Undervoltage */
#define SBC_FS26_FS_LDO2_UV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_LDO2_UV_SHIFT)
/* Undervoltage Reported on LDO2 */
#define SBC_FS26_FS_LDO2_UV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_LDO2_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_LDO2_OV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_LDO2_OV_SHIFT)
/* Overvoltage Reported on LDO2 */
#define SBC_FS26_FS_LDO2_OV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_LDO2_OV_SHIFT)

/* No Undervoltage */
#define SBC_FS26_FS_LDO1_UV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_LDO1_UV_SHIFT)
/* Undervoltage Reported on LDO1 */
#define SBC_FS26_FS_LDO1_UV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_LDO1_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_LDO1_OV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_LDO1_OV_SHIFT)
/* Overvoltage Reported on LDO1 */
#define SBC_FS26_FS_LDO1_OV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_LDO1_OV_SHIFT)

/* No Undervoltage */
#define SBC_FS26_FS_CORE_UV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_CORE_UV_SHIFT)
/* Undervoltage Reported on VCORE */
#define SBC_FS26_FS_CORE_UV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_CORE_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_CORE_OV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_CORE_OV_SHIFT)
/* Overvoltage Reported on VCORE */
#define SBC_FS26_FS_CORE_OV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_CORE_OV_SHIFT)

/* No Undervoltage */
#define SBC_FS26_FS_VPRE_UV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_VPRE_UV_SHIFT)
/* Undervoltage Reported on VPRE */
#define SBC_FS26_FS_VPRE_UV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_VPRE_UV_SHIFT)

/* No Overvoltage */
#define SBC_FS26_FS_VPRE_OV_NO_EVENT         (((uint16)0x0000U) << SBC_FS26_FS_VPRE_OV_SHIFT)
/* Overvoltage Reported on VPRE */
#define SBC_FS26_FS_VPRE_OV_EVENT            (((uint16)0x0001U) << SBC_FS26_FS_VPRE_OV_SHIFT)

/******************************************************************************/
/* FS_RELEASE_FS0B_FS1B - Type: RW                                            */
/******************************************************************************/

#define SBC_FS26_FS_RELEASE_FS0B_FS1B_ADDR    ((uint8)0x11U)
#define SBC_FS26_FS_RELEASE_FS0B_FS1B_DEFAULT ((uint16)0x0000U)

/* Secure 16 bits word to release FS0b and/or FS1b. FS outputs code part. */
#define SBC_FS26_FS_RELEASE_FS_OUTPUT_MASK   ((uint16)0xE000U)
#define SBC_FS26_FS_RELEASE_FS_OUTPUT_SHIFT  ((uint16)0x000DU)
/* Secure 16 bits word to release FS0b and/or FS1b. WD token part. */
#define SBC_FS26_FS_RELEASE_WD_TOKEN_MASK    ((uint16)0x1FFFU)
#define SBC_FS26_FS_RELEASE_WD_TOKEN_SHIFT   ((uint16)0x0000U)

/* Release FS0b only */
#define SBC_FS26_FS_RELEASE_OUTPUT_FS0B      (((uint16)0x0003U) << SBC_FS26_FS_RELEASE_FS_OUTPUT_SHIFT)
/* Release FS0b and FS1b */
#define SBC_FS26_FS_RELEASE_OUTPUT_FS0B_FS1B (((uint16)0x0005U) << SBC_FS26_FS_RELEASE_FS_OUTPUT_SHIFT)
/* Release FS1b only */
#define SBC_FS26_FS_RELEASE_OUTPUT_FS1B      (((uint16)0x0006U) << SBC_FS26_FS_RELEASE_FS_OUTPUT_SHIFT)

/******************************************************************************/
/* FS_SAFE_IOS_1 - Type: RW                                                   */
/******************************************************************************/

#define SBC_FS26_FS_SAFE_IOS_1_ADDR          ((uint8)0x12U)
#define SBC_FS26_FS_SAFE_IOS_1_DEFAULT       ((uint16)0x0000U)

/* Go Back to INIT Fail Safe Request */
#define SBC_FS26_FS_GOTO_INIT_MASK           ((uint16)0x0002U)
#define SBC_FS26_FS_GOTO_INIT_SHIFT          ((uint16)0x0001U)
/* Request an assertion of FS1b */
#define SBC_FS26_FS_FS1B_REQ_MASK            ((uint16)0x0004U)
#define SBC_FS26_FS_FS1B_REQ_SHIFT           ((uint16)0x0002U)
/* Report a FS1b short to HIGH */
#define SBC_FS26_FS_FS1B_DIAG_MASK           ((uint16)0x0008U)
#define SBC_FS26_FS_FS1B_DIAG_SHIFT          ((uint16)0x0003U)
/* Sense of FS1b pad */
#define SBC_FS26_FS_FS1B_SNS_MASK            ((uint16)0x0010U)
#define SBC_FS26_FS_FS1B_SNS_SHIFT           ((uint16)0x0004U)
/* FS1b Driver - Digital Command */
#define SBC_FS26_FS_FS1B_DRV_MASK            ((uint16)0x0020U)
#define SBC_FS26_FS_FS1B_DRV_SHIFT           ((uint16)0x0005U)
/* Request an assertion of FS0b */
#define SBC_FS26_FS_FS0B_REQ_MASK            ((uint16)0x0040U)
#define SBC_FS26_FS_FS0B_REQ_SHIFT           ((uint16)0x0006U)
/* Report a FS0b short to HIGH */
#define SBC_FS26_FS_FS0B_DIAG_MASK           ((uint16)0x0080U)
#define SBC_FS26_FS_FS0B_DIAG_SHIFT          ((uint16)0x0007U)
/* Sense of FS0b pad */
#define SBC_FS26_FS_FS0B_SNS_MASK            ((uint16)0x0100U)
#define SBC_FS26_FS_FS0B_SNS_SHIFT           ((uint16)0x0008U)
/* FS0b Driver - Digital Command */
#define SBC_FS26_FS_FS0B_DRV_MASK            ((uint16)0x0200U)
#define SBC_FS26_FS_FS0B_DRV_SHIFT           ((uint16)0x0009U)
/* Request an assertion of Reset */
#define SBC_FS26_FS_RSTB_REQ_MASK            ((uint16)0x0400U)
#define SBC_FS26_FS_RSTB_REQ_SHIFT           ((uint16)0x000AU)
/* Report a Reset short to HIGH */
#define SBC_FS26_FS_RSTB_DIAG_MASK           ((uint16)0x0800U)
#define SBC_FS26_FS_RSTB_DIAG_SHIFT          ((uint16)0x000BU)
/* Report a Reset Event (latched) */
#define SBC_FS26_FS_RSTB_EVENT_MASK          ((uint16)0x1000U)
#define SBC_FS26_FS_RSTB_EVENT_SHIFT         ((uint16)0x000CU)
/* Sense of RSTb pad */
#define SBC_FS26_FS_RSTB_SNS_MASK            ((uint16)0x2000U)
#define SBC_FS26_FS_RSTB_SNS_SHIFT           ((uint16)0x000DU)
/* RSTb Driver - Digital Command */
#define SBC_FS26_FS_RSTB_DRV_MASK            ((uint16)0x4000U)
#define SBC_FS26_FS_RSTB_DRV_SHIFT           ((uint16)0x000EU)
/* Report an External Reset */
#define SBC_FS26_FS_EXT_RSTB_MASK            ((uint16)0x8000U)
#define SBC_FS26_FS_EXT_RSTB_SHIFT           ((uint16)0x000FU)

/* No action */
#define SBC_FS26_FS_GOTO_INIT_NO_ACTION      (((uint16)0x0000U) << SBC_FS26_FS_GOTO_INIT_SHIFT)
/* Go back to INIT FS */
#define SBC_FS26_FS_GOTO_INIT_INIT           (((uint16)0x0001U) << SBC_FS26_FS_GOTO_INIT_SHIFT)

/* No action */
#define SBC_FS26_FS_FS1B_REQ_NO_ACTION       (((uint16)0x0000U) << SBC_FS26_FS_FS1B_REQ_SHIFT)
/* FS1b assertion */
#define SBC_FS26_FS_FS1B_REQ_ASSERT          (((uint16)0x0001U) << SBC_FS26_FS_FS1B_REQ_SHIFT)

/* No Failure */
#define SBC_FS26_FS_FS1B_DIAG_NO_FAILURE     (((uint16)0x0000U) << SBC_FS26_FS_FS1B_DIAG_SHIFT)
/* Short to High detected */
#define SBC_FS26_FS_FS1B_DIAG_SHORT          (((uint16)0x0001U) << SBC_FS26_FS_FS1B_DIAG_SHIFT)

/* FS1b pad sensed low */
#define SBC_FS26_FS_FS1B_SNS_LOW             (((uint16)0x0000U) << SBC_FS26_FS_FS1B_SNS_SHIFT)
/* FS1b pad sensed High */
#define SBC_FS26_FS_FS1B_SNS_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_FS1B_SNS_SHIFT)

/* FS1b Driver command sensed Low */
#define SBC_FS26_FS_FS1B_DRV_LOW             (((uint16)0x0000U) << SBC_FS26_FS_FS1B_DRV_SHIFT)
/* FS1b Driver command sensed High */
#define SBC_FS26_FS_FS1B_DRV_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_FS1B_DRV_SHIFT)

/* No action */
#define SBC_FS26_FS_FS0B_REQ_NO_ACTION       (((uint16)0x0000U) << SBC_FS26_FS_FS0B_REQ_SHIFT)
/* FS0b assertion */
#define SBC_FS26_FS_FS0B_REQ_ASSERT          (((uint16)0x0001U) << SBC_FS26_FS_FS0B_REQ_SHIFT)

/* No Failure */
#define SBC_FS26_FS_FS0B_DIAG_NO_FAILURE     (((uint16)0x0000U) << SBC_FS26_FS_FS0B_DIAG_SHIFT)
/* Short to High detected */
#define SBC_FS26_FS_FS0B_DIAG_SHORT          (((uint16)0x0001U) << SBC_FS26_FS_FS0B_DIAG_SHIFT)

/* FS0b pad sensed low */
#define SBC_FS26_FS_FS0B_SNS_LOW             (((uint16)0x0000U) << SBC_FS26_FS_FS0B_SNS_SHIFT)
/* FS0b pad sensed High */
#define SBC_FS26_FS_FS0B_SNS_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_FS0B_SNS_SHIFT)

/* FS0b Driver command sensed Low */
#define SBC_FS26_FS_FS0B_DRV_LOW             (((uint16)0x0000U) << SBC_FS26_FS_FS0B_DRV_SHIFT)
/* FS0b Driver command sensed High */
#define SBC_FS26_FS_FS0B_DRV_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_FS0B_DRV_SHIFT)

/* No action */
#define SBC_FS26_FS_RSTB_REQ_NO_ACTION       (((uint16)0x0000U) << SBC_FS26_FS_RSTB_REQ_SHIFT)
/* RSTb assertion (pulse) */
#define SBC_FS26_FS_RSTB_REQ_ASSERT          (((uint16)0x0001U) << SBC_FS26_FS_RSTB_REQ_SHIFT)

/* No Failure */
#define SBC_FS26_FS_RSTB_DIAG_NO_FAILURE     (((uint16)0x0000U) << SBC_FS26_FS_RSTB_DIAG_SHIFT)
/* Short to High detected */
#define SBC_FS26_FS_RSTB_DIAG_SHORT          (((uint16)0x0001U) << SBC_FS26_FS_RSTB_DIAG_SHIFT)

/* No Failure */
#define SBC_FS26_FS_RSTB_EVENT_NO_RESET      (((uint16)0x0000U) << SBC_FS26_FS_RSTB_EVENT_SHIFT)
/* Reset Occurred */
#define SBC_FS26_FS_RSTB_EVENT_RESET         (((uint16)0x0001U) << SBC_FS26_FS_RSTB_EVENT_SHIFT)

/* RSTb pad sensed low */
#define SBC_FS26_FS_RSTB_SNS_LOW             (((uint16)0x0000U) << SBC_FS26_FS_RSTB_SNS_SHIFT)
/* RSTb pad sensed High */
#define SBC_FS26_FS_RSTB_SNS_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_RSTB_SNS_SHIFT)

/* RSTb Driver command sensed Low */
#define SBC_FS26_FS_RSTB_DRV_LOW             (((uint16)0x0000U) << SBC_FS26_FS_RSTB_DRV_SHIFT)
/* RSTb Driver command sensed High */
#define SBC_FS26_FS_RSTB_DRV_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_RSTB_DRV_SHIFT)

/* No External Reset */
#define SBC_FS26_FS_EXT_RSTB_NO_EVENT        (((uint16)0x0000U) << SBC_FS26_FS_EXT_RSTB_SHIFT)
/* External Reset */
#define SBC_FS26_FS_EXT_RSTB_EVENT           (((uint16)0x0001U) << SBC_FS26_FS_EXT_RSTB_SHIFT)

/******************************************************************************/
/* FS_SAFE_IOS_2 - Type: RW                                                   */
/******************************************************************************/

#define SBC_FS26_FS_SAFE_IOS_2_ADDR          ((uint8)0x13U)
#define SBC_FS26_FS_SAFE_IOS_2_DEFAULT       ((uint16)0x0000U)

/* FS1b duration timing when low */
#define SBC_FS26_FS_FS1B_TDUR_MASK           ((uint16)0x001FU)
#define SBC_FS26_FS_FS1B_TDUR_SHIFT          ((uint16)0x0000U)
/* FS1b delay after assertion of FS0b */
#define SBC_FS26_FS_FS1B_TDELAY_MASK         ((uint16)0x03E0U)
#define SBC_FS26_FS_FS1B_TDELAY_SHIFT        ((uint16)0x0005U)

/* 0 ms (no assertion of FS0b) */
#define SBC_FS26_FS_FS1B_TDUR_0MS            (((uint16)0x0000U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 5 ms */
#define SBC_FS26_FS_FS1B_TDUR_5MS            (((uint16)0x0001U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 10 ms */
#define SBC_FS26_FS_FS1B_TDUR_10MS           (((uint16)0x0002U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 15 ms */
#define SBC_FS26_FS_FS1B_TDUR_15MS           (((uint16)0x0003U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 20 ms */
#define SBC_FS26_FS_FS1B_TDUR_20MS           (((uint16)0x0004U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 25 ms */
#define SBC_FS26_FS_FS1B_TDUR_25MS           (((uint16)0x0005U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 30 ms */
#define SBC_FS26_FS_FS1B_TDUR_30MS           (((uint16)0x0006U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 40 ms */
#define SBC_FS26_FS_FS1B_TDUR_40MS           (((uint16)0x0007U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 50 ms */
#define SBC_FS26_FS_FS1B_TDUR_50MS           (((uint16)0x0008U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 60 ms */
#define SBC_FS26_FS_FS1B_TDUR_60MS           (((uint16)0x0009U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 80 ms */
#define SBC_FS26_FS_FS1B_TDUR_80MS           (((uint16)0x000AU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 100 ms */
#define SBC_FS26_FS_FS1B_TDUR_100MS          (((uint16)0x000BU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 125 ms */
#define SBC_FS26_FS_FS1B_TDUR_125MS          (((uint16)0x000CU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 150 ms */
#define SBC_FS26_FS_FS1B_TDUR_150MS          (((uint16)0x000DU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 175 ms */
#define SBC_FS26_FS_FS1B_TDUR_175MS          (((uint16)0x000EU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 200 ms */
#define SBC_FS26_FS_FS1B_TDUR_200MS          (((uint16)0x000FU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 225 ms */
#define SBC_FS26_FS_FS1B_TDUR_225MS          (((uint16)0x0010U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 250 ms */
#define SBC_FS26_FS_FS1B_TDUR_250MS          (((uint16)0x0011U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 300 ms */
#define SBC_FS26_FS_FS1B_TDUR_300MS          (((uint16)0x0012U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 400 ms */
#define SBC_FS26_FS_FS1B_TDUR_400MS          (((uint16)0x0013U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 500 ms */
#define SBC_FS26_FS_FS1B_TDUR_500MS          (((uint16)0x0014U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 600 ms */
#define SBC_FS26_FS_FS1B_TDUR_600MS          (((uint16)0x0015U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 700 ms */
#define SBC_FS26_FS_FS1B_TDUR_700MS          (((uint16)0x0016U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 800 ms */
#define SBC_FS26_FS_FS1B_TDUR_800MS          (((uint16)0x0017U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 1 s */
#define SBC_FS26_FS_FS1B_TDUR_1S             (((uint16)0x0018U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 2 s */
#define SBC_FS26_FS_FS1B_TDUR_2S             (((uint16)0x0019U) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 4 s */
#define SBC_FS26_FS_FS1B_TDUR_4S             (((uint16)0x001AU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 5 s */
#define SBC_FS26_FS_FS1B_TDUR_5S             (((uint16)0x001BU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 6 s */
#define SBC_FS26_FS_FS1B_TDUR_6S             (((uint16)0x001CU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 8 s */
#define SBC_FS26_FS_FS1B_TDUR_8S             (((uint16)0x001DU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* 10 s */
#define SBC_FS26_FS_FS1B_TDUR_10S            (((uint16)0x001EU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)
/* Infinite (FS1b released by MCU) */
#define SBC_FS26_FS_FS1B_TDUR_INFINITE       (((uint16)0x001FU) << SBC_FS26_FS_FS1B_TDUR_SHIFT)

/* 0 ms (start with FS0b - no delay) */
#define SBC_FS26_FS_FS1B_TDELAY_0MS          (((uint16)0x0000U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 5 ms */
#define SBC_FS26_FS_FS1B_TDELAY_5MS          (((uint16)0x0001U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 10 ms */
#define SBC_FS26_FS_FS1B_TDELAY_10MS         (((uint16)0x0002U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 15 ms */
#define SBC_FS26_FS_FS1B_TDELAY_15MS         (((uint16)0x0003U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 20 ms */
#define SBC_FS26_FS_FS1B_TDELAY_20MS         (((uint16)0x0004U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 25 ms */
#define SBC_FS26_FS_FS1B_TDELAY_25MS         (((uint16)0x0005U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 30 ms */
#define SBC_FS26_FS_FS1B_TDELAY_30MS         (((uint16)0x0006U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 40 ms */
#define SBC_FS26_FS_FS1B_TDELAY_40MS         (((uint16)0x0007U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 50 ms */
#define SBC_FS26_FS_FS1B_TDELAY_50MS         (((uint16)0x0008U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 60 ms */
#define SBC_FS26_FS_FS1B_TDELAY_60MS         (((uint16)0x0009U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 80 ms */
#define SBC_FS26_FS_FS1B_TDELAY_80MS         (((uint16)0x000AU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 100 ms */
#define SBC_FS26_FS_FS1B_TDELAY_100MS        (((uint16)0x000BU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 125 ms */
#define SBC_FS26_FS_FS1B_TDELAY_125MS        (((uint16)0x000CU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 150 ms */
#define SBC_FS26_FS_FS1B_TDELAY_150MS        (((uint16)0x000DU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 175 ms */
#define SBC_FS26_FS_FS1B_TDELAY_175MS        (((uint16)0x000EU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 200 ms */
#define SBC_FS26_FS_FS1B_TDELAY_200MS        (((uint16)0x000FU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 225 ms */
#define SBC_FS26_FS_FS1B_TDELAY_225MS        (((uint16)0x0010U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 250 ms */
#define SBC_FS26_FS_FS1B_TDELAY_250MS        (((uint16)0x0011U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 300 ms */
#define SBC_FS26_FS_FS1B_TDELAY_300MS        (((uint16)0x0012U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 400 ms */
#define SBC_FS26_FS_FS1B_TDELAY_400MS        (((uint16)0x0013U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 500 ms */
#define SBC_FS26_FS_FS1B_TDELAY_500MS        (((uint16)0x0014U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 600 ms */
#define SBC_FS26_FS_FS1B_TDELAY_600MS        (((uint16)0x0015U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 700 ms */
#define SBC_FS26_FS_FS1B_TDELAY_700MS        (((uint16)0x0016U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 800 ms */
#define SBC_FS26_FS_FS1B_TDELAY_800MS        (((uint16)0x0017U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 900 ms */
#define SBC_FS26_FS_FS1B_TDELAY_900MS        (((uint16)0x0018U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 1 s */
#define SBC_FS26_FS_FS1B_TDELAY_1S           (((uint16)0x0019U) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 2 s */
#define SBC_FS26_FS_FS1B_TDELAY_2S           (((uint16)0x001AU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 4 s */
#define SBC_FS26_FS_FS1B_TDELAY_4S           (((uint16)0x001BU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 5 s */
#define SBC_FS26_FS_FS1B_TDELAY_5S           (((uint16)0x001CU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 6 s */
#define SBC_FS26_FS_FS1B_TDELAY_6S           (((uint16)0x001DU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 8 s */
#define SBC_FS26_FS_FS1B_TDELAY_8S           (((uint16)0x001EU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)
/* 10 s */
#define SBC_FS26_FS_FS1B_TDELAY_10S          (((uint16)0x001FU) << SBC_FS26_FS_FS1B_TDELAY_SHIFT)

/******************************************************************************/
/* FS_DIAG_SAFETY1 - Type: RW                                                 */
/******************************************************************************/

#define SBC_FS26_FS_DIAG_SAFETY1_ADDR        ((uint8)0x14U)
#define SBC_FS26_FS_DIAG_SAFETY1_DEFAULT     ((uint16)0x0000U)

/* LBIST Status (MSB = LBIST_CHK_PAT_OK, LSB = LBIST_CHECKER_OK) */
#define SBC_FS26_FS_LBIST_STATUS_MASK        ((uint16)0x0003U)
#define SBC_FS26_FS_LBIST_STATUS_SHIFT       ((uint16)0x0000U)
/* Drift of the Fail Safe Oscillator */
#define SBC_FS26_FS_FS_OSC_DRIFT_MASK        ((uint16)0x0004U)
#define SBC_FS26_FS_FS_OSC_DRIFT_SHIFT       ((uint16)0x0002U)
/* FS SPI communication error - CRC */
#define SBC_FS26_FS_SPI_FS_CRC_MASK          ((uint16)0x0008U)
#define SBC_FS26_FS_SPI_FS_CRC_SHIFT         ((uint16)0x0003U)
/* Invalid FS SPI access (wrong write or read, Write to INIT registers in normal mode, or Wrong address) */
#define SBC_FS26_FS_SPI_FS_REQ_MASK          ((uint16)0x0010U)
#define SBC_FS26_FS_SPI_FS_REQ_SHIFT         ((uint16)0x0004U)
/* FS SPI SCLK Error detection */
#define SBC_FS26_FS_SPI_FS_CLK_MASK          ((uint16)0x0020U)
#define SBC_FS26_FS_SPI_FS_CLK_SHIFT         ((uint16)0x0005U)
/* Diagnostic on ABIST on Demand */
#define SBC_FS26_FS_ABIST2_DONE_MASK         ((uint16)0x0040U)
#define SBC_FS26_FS_ABIST2_DONE_SHIFT        ((uint16)0x0006U)
/* Report ABIST 2 status */
#define SBC_FS26_FS_ABIST2_PASS_MASK         ((uint16)0x0080U)
#define SBC_FS26_FS_ABIST2_PASS_SHIFT        ((uint16)0x0007U)
/* Diagnostic on ABIST 1 */
#define SBC_FS26_FS_ABIST1_PASS_MASK         ((uint16)0x0100U)
#define SBC_FS26_FS_ABIST1_PASS_SHIFT        ((uint16)0x0008U)
/* WD Refresh status - Timing */
#define SBC_FS26_FS_BAD_WD_TIMING_MASK       ((uint16)0x0200U)
#define SBC_FS26_FS_BAD_WD_TIMING_SHIFT      ((uint16)0x0009U)
/* WD Refresh status - Data */
#define SBC_FS26_FS_BAD_WD_DATA_MASK         ((uint16)0x0400U)
#define SBC_FS26_FS_BAD_WD_DATA_SHIFT        ((uint16)0x000AU)

/* LBIST FAIL */
#define SBC_FS26_FS_LBIST_STATUS_FAIL        (((uint16)0x0000U) << SBC_FS26_FS_LBIST_STATUS_SHIFT)
/* LBIST BYPASSED */
#define SBC_FS26_FS_LBIST_STATUS_BYPASSED    (((uint16)0x0001U) << SBC_FS26_FS_LBIST_STATUS_SHIFT)
/* LBIST FAIL */
#define SBC_FS26_FS_LBIST_STATUS_FAIL_0      (((uint16)0x0002U) << SBC_FS26_FS_LBIST_STATUS_SHIFT)
/* LBIST OK */
#define SBC_FS26_FS_LBIST_STATUS_OK          (((uint16)0x0003U) << SBC_FS26_FS_LBIST_STATUS_SHIFT)

/* No Drift */
#define SBC_FS26_FS_FS_OSC_DRIFT_NO_DRIFT    (((uint16)0x0000U) << SBC_FS26_FS_FS_OSC_DRIFT_SHIFT)
/* Oscillator Drift */
#define SBC_FS26_FS_FS_OSC_DRIFT_DRIFT       (((uint16)0x0001U) << SBC_FS26_FS_FS_OSC_DRIFT_SHIFT)

/* No Error */
#define SBC_FS26_FS_SPI_FS_CRC_NO_ERROR      (((uint16)0x0000U) << SBC_FS26_FS_SPI_FS_CRC_SHIFT)
/* Error detected in the CRC */
#define SBC_FS26_FS_SPI_FS_CRC_ERROR         (((uint16)0x0001U) << SBC_FS26_FS_SPI_FS_CRC_SHIFT)

/* No Error */
#define SBC_FS26_FS_SPI_FS_REQ_NO_ERROR      (((uint16)0x0000U) << SBC_FS26_FS_SPI_FS_REQ_SHIFT)
/* SPI Violation */
#define SBC_FS26_FS_SPI_FS_REQ_ERROR         (((uint16)0x0001U) << SBC_FS26_FS_SPI_FS_REQ_SHIFT)

/* No Error */
#define SBC_FS26_FS_SPI_FS_CLK_NO_ERROR      (((uint16)0x0000U) << SBC_FS26_FS_SPI_FS_CLK_SHIFT)
/* Wrong number of CLK Cycles (other than 32) */
#define SBC_FS26_FS_SPI_FS_CLK_ERROR         (((uint16)0x0001U) << SBC_FS26_FS_SPI_FS_CLK_SHIFT)

/* ABIST on demand not finish */
#define SBC_FS26_FS_ABIST2_DONE_NOT_FINISHED (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_DONE_SHIFT)
/* ABIST On Demand finish */
#define SBC_FS26_FS_ABIST2_DONE_PASS         (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_DONE_SHIFT)

/* ABIST on demand fail or not execute */
#define SBC_FS26_FS_ABIST2_PASS_FAIL         (((uint16)0x0000U) << SBC_FS26_FS_ABIST2_PASS_SHIFT)
/* ABIST on demand PASS */
#define SBC_FS26_FS_ABIST2_PASS_PASS         (((uint16)0x0001U) << SBC_FS26_FS_ABIST2_PASS_SHIFT)

/* ABIST Fail or not executed */
#define SBC_FS26_FS_ABIST1_PASS_FAIL         (((uint16)0x0000U) << SBC_FS26_FS_ABIST1_PASS_SHIFT)
/* ABIST 1 Pass */
#define SBC_FS26_FS_ABIST1_PASS_PASS         (((uint16)0x0001U) << SBC_FS26_FS_ABIST1_PASS_SHIFT)

/* Good WD Refresh */
#define SBC_FS26_FS_BAD_WD_TIMING_GOOD       (((uint16)0x0000U) << SBC_FS26_FS_BAD_WD_TIMING_SHIFT)
/* Bad WD refresh, Error in the Timing (window) */
#define SBC_FS26_FS_BAD_WD_TIMING_BAD        (((uint16)0x0001U) << SBC_FS26_FS_BAD_WD_TIMING_SHIFT)

/* Good WD Refresh */
#define SBC_FS26_FS_BAD_WD_DATA_GOOD         (((uint16)0x0000U) << SBC_FS26_FS_BAD_WD_DATA_SHIFT)
/* Bad WD refresh, Error in the Data */
#define SBC_FS26_FS_BAD_WD_DATA_BAD          (((uint16)0x0001U) << SBC_FS26_FS_BAD_WD_DATA_SHIFT)

/******************************************************************************/
/* FS_DIAG_SAFETY2 - Type: RW                                                 */
/******************************************************************************/

#define SBC_FS26_FS_DIAG_SAFETY2_ADDR        ((uint8)0x15U)
#define SBC_FS26_FS_DIAG_SAFETY2_DEFAULT     ((uint16)0x0000U)

/* Report ERRMON pin status */
#define SBC_FS26_FS_ERRMON_PIN_STATUS_MASK   ((uint16)0x0001U)
#define SBC_FS26_FS_ERRMON_PIN_STATUS_SHIFT  ((uint16)0x0000U)
/* Report an error in the ERRMON input */
#define SBC_FS26_FS_ERRMON_MASK              ((uint16)0x0002U)
#define SBC_FS26_FS_ERRMON_SHIFT             ((uint16)0x0001U)
/* Acknowledge ERRMON Failure Timer */
#define SBC_FS26_FS_ERRMON_ACK_MASK          ((uint16)0x0004U)
#define SBC_FS26_FS_ERRMON_ACK_SHIFT         ((uint16)0x0002U)
/* Sense of FCCU2 */
#define SBC_FS26_FS_FCCU2_RT_MASK            ((uint16)0x0008U)
#define SBC_FS26_FS_FCCU2_RT_SHIFT           ((uint16)0x0003U)
/* Sense of FCCU1 */
#define SBC_FS26_FS_FCCU1_RT_MASK            ((uint16)0x0010U)
#define SBC_FS26_FS_FCCU1_RT_SHIFT           ((uint16)0x0004U)
/* Report an error in the FCCU2 input */
#define SBC_FS26_FS_FCCU2_MASK               ((uint16)0x0020U)
#define SBC_FS26_FS_FCCU2_SHIFT              ((uint16)0x0005U)
/* Report an error in the FCCU1 input */
#define SBC_FS26_FS_FCCU1_MASK               ((uint16)0x0040U)
#define SBC_FS26_FS_FCCU1_SHIFT              ((uint16)0x0006U)
/* Report an error in the FCCU12 input */
#define SBC_FS26_FS_FCCU12_MASK              ((uint16)0x0080U)
#define SBC_FS26_FS_FCCU12_SHIFT             ((uint16)0x0007U)

/* Low level */
#define SBC_FS26_FS_ERRMON_PIN_STATUS_LOW    (((uint16)0x0000U) << SBC_FS26_FS_ERRMON_PIN_STATUS_SHIFT)
/* High level */
#define SBC_FS26_FS_ERRMON_PIN_STATUS_HIGH   (((uint16)0x0001U) << SBC_FS26_FS_ERRMON_PIN_STATUS_SHIFT)

/* No error */
#define SBC_FS26_FS_ERRMON_NO_ERROR          (((uint16)0x0000U) << SBC_FS26_FS_ERRMON_SHIFT)
/* Error Detected */
#define SBC_FS26_FS_ERRMON_ERROR             (((uint16)0x0001U) << SBC_FS26_FS_ERRMON_SHIFT)

/* No error */
#define SBC_FS26_FS_ERRMON_ACK_NO_ERROR      (((uint16)0x0000U) << SBC_FS26_FS_ERRMON_ACK_SHIFT)
/* Acknowledge ERRMON timeout */
#define SBC_FS26_FS_ERRMON_ACK_TIMEOUT       (((uint16)0x0001U) << SBC_FS26_FS_ERRMON_ACK_SHIFT)

/* FCCU2 Low */
#define SBC_FS26_FS_FCCU2_RT_LOW             (((uint16)0x0000U) << SBC_FS26_FS_FCCU2_RT_SHIFT)
/* FCCU2 Low */
#define SBC_FS26_FS_FCCU2_RT_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_FCCU2_RT_SHIFT)

/* FCCU1 Low */
#define SBC_FS26_FS_FCCU1_RT_LOW             (((uint16)0x0000U) << SBC_FS26_FS_FCCU1_RT_SHIFT)
/* FCCU1 Low */
#define SBC_FS26_FS_FCCU1_RT_HIGH            (((uint16)0x0001U) << SBC_FS26_FS_FCCU1_RT_SHIFT)

/* No error */
#define SBC_FS26_FS_FCCU2_NO_ERROR           (((uint16)0x0000U) << SBC_FS26_FS_FCCU2_SHIFT)
/* Error Detected */
#define SBC_FS26_FS_FCCU2_ERROR              (((uint16)0x0001U) << SBC_FS26_FS_FCCU2_SHIFT)

/* No error */
#define SBC_FS26_FS_FCCU1_NO_ERROR           (((uint16)0x0000U) << SBC_FS26_FS_FCCU1_SHIFT)
/* Error Detected */
#define SBC_FS26_FS_FCCU1_ERROR              (((uint16)0x0001U) << SBC_FS26_FS_FCCU1_SHIFT)

/* No error */
#define SBC_FS26_FS_FCCU12_NO_ERROR          (((uint16)0x0000U) << SBC_FS26_FS_FCCU12_SHIFT)
/* Error Detected */
#define SBC_FS26_FS_FCCU12_ERROR             (((uint16)0x0001U) << SBC_FS26_FS_FCCU12_SHIFT)

/******************************************************************************/
/* FS_INTB_MASK - Type: RW                                                    */
/******************************************************************************/

#define SBC_FS26_FS_INTB_MASK_ADDR           ((uint8)0x16U)
#define SBC_FS26_FS_INTB_MASK_DEFAULT        ((uint16)0x0000U)

/* Interruption Mask on ERRMON */
#define SBC_FS26_FS_ERRMON_M_MASK            ((uint16)0x0010U)
#define SBC_FS26_FS_ERRMON_M_SHIFT           ((uint16)0x0004U)
/* Interruption Mask on BAD_WD_REFRESH */
#define SBC_FS26_FS_BAD_WD_M_MASK            ((uint16)0x0020U)
#define SBC_FS26_FS_BAD_WD_M_SHIFT           ((uint16)0x0005U)
/* Interruption Mask on FCCU2 */
#define SBC_FS26_FS_FCCU2_M_MASK             ((uint16)0x0040U)
#define SBC_FS26_FS_FCCU2_M_SHIFT            ((uint16)0x0006U)
/* Interruption Mask on FCCU1 */
#define SBC_FS26_FS_FCCU1_M_MASK             ((uint16)0x0080U)
#define SBC_FS26_FS_FCCU1_M_SHIFT            ((uint16)0x0007U)
/* Interruption Mask on VMON_EXT event */
#define SBC_FS26_FS_EXT_M_MASK               ((uint16)0x0100U)
#define SBC_FS26_FS_EXT_M_SHIFT              ((uint16)0x0008U)
/* Interruption Mask on VMON_REF event */
#define SBC_FS26_FS_REF_M_MASK               ((uint16)0x0200U)
#define SBC_FS26_FS_REF_M_SHIFT              ((uint16)0x0009U)
/* Interruption Mask on VMON_TRK2 event */
#define SBC_FS26_FS_TRK2_M_MASK              ((uint16)0x0400U)
#define SBC_FS26_FS_TRK2_M_SHIFT             ((uint16)0x000AU)
/* Interruption Mask on VMON_TRK1 event */
#define SBC_FS26_FS_TRK1_M_MASK              ((uint16)0x0800U)
#define SBC_FS26_FS_TRK1_M_SHIFT             ((uint16)0x000BU)
/* Interruption Mask on VMON_LDO2 event */
#define SBC_FS26_FS_LDO2_M_MASK              ((uint16)0x1000U)
#define SBC_FS26_FS_LDO2_M_SHIFT             ((uint16)0x000CU)
/* Interruption Mask on VMON_LDO1 event */
#define SBC_FS26_FS_LDO1_M_MASK              ((uint16)0x2000U)
#define SBC_FS26_FS_LDO1_M_SHIFT             ((uint16)0x000DU)
/* Interruption Mask on VMON_CORE event */
#define SBC_FS26_FS_CORE_M_MASK              ((uint16)0x4000U)
#define SBC_FS26_FS_CORE_M_SHIFT             ((uint16)0x000EU)
/* Interruption Mask on VMON_PRE event */
#define SBC_FS26_FS_VPRE_M_MASK              ((uint16)0x8000U)
#define SBC_FS26_FS_VPRE_M_SHIFT             ((uint16)0x000FU)

/* Interruption Not Masked */
#define SBC_FS26_FS_ERRMON_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_FS_ERRMON_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_ERRMON_M_MASKED          (((uint16)0x0001U) << SBC_FS26_FS_ERRMON_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_BAD_WD_M_NOT_MASKED      (((uint16)0x0000U) << SBC_FS26_FS_BAD_WD_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_BAD_WD_M_MASKED          (((uint16)0x0001U) << SBC_FS26_FS_BAD_WD_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_FCCU2_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_FS_FCCU2_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_FCCU2_M_MASKED           (((uint16)0x0001U) << SBC_FS26_FS_FCCU2_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_FCCU1_M_NOT_MASKED       (((uint16)0x0000U) << SBC_FS26_FS_FCCU1_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_FCCU1_M_MASKED           (((uint16)0x0001U) << SBC_FS26_FS_FCCU1_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_EXT_M_NOT_MASKED         (((uint16)0x0000U) << SBC_FS26_FS_EXT_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_EXT_M_MASKED             (((uint16)0x0001U) << SBC_FS26_FS_EXT_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_REF_M_NOT_MASKED         (((uint16)0x0000U) << SBC_FS26_FS_REF_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_REF_M_MASKED             (((uint16)0x0001U) << SBC_FS26_FS_REF_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_TRK2_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_FS_TRK2_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_TRK2_M_MASKED            (((uint16)0x0001U) << SBC_FS26_FS_TRK2_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_TRK1_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_FS_TRK1_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_TRK1_M_MASKED            (((uint16)0x0001U) << SBC_FS26_FS_TRK1_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_LDO2_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_FS_LDO2_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_LDO2_M_MASKED            (((uint16)0x0001U) << SBC_FS26_FS_LDO2_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_LDO1_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_FS_LDO1_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_LDO1_M_MASKED            (((uint16)0x0001U) << SBC_FS26_FS_LDO1_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_CORE_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_FS_CORE_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_CORE_M_MASKED            (((uint16)0x0001U) << SBC_FS26_FS_CORE_M_SHIFT)

/* Interruption Not Masked */
#define SBC_FS26_FS_VPRE_M_NOT_MASKED        (((uint16)0x0000U) << SBC_FS26_FS_VPRE_M_SHIFT)
/* Interruption Masked */
#define SBC_FS26_FS_VPRE_M_MASKED            (((uint16)0x0001U) << SBC_FS26_FS_VPRE_M_SHIFT)

/******************************************************************************/
/* FS_STATES - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_FS_STATES_ADDR              ((uint8)0x17U)
#define SBC_FS26_FS_STATES_DEFAULT           ((uint16)0x0000U)

/* Actual State of the Fail Safe State machine */
#define SBC_FS26_FS_FS_STATES_MASK           ((uint16)0x001FU)
#define SBC_FS26_FS_FS_STATES_SHIFT          ((uint16)0x0000U)
/* INIT Register Corruption detection */
#define SBC_FS26_FS_REG_CORRUPT_MASK         ((uint16)0x0800U)
#define SBC_FS26_FS_REG_CORRUPT_SHIFT        ((uint16)0x000BU)
/* OTP bits corruption detection (5ms cyclic check) */
#define SBC_FS26_FS_OTP_CORRUPT_MASK         ((uint16)0x1000U)
#define SBC_FS26_FS_OTP_CORRUPT_SHIFT        ((uint16)0x000CU)
/* DEBUG MODE Status */
#define SBC_FS26_FS_DBG_MODE_MASK            ((uint16)0x2000U)
#define SBC_FS26_FS_DBG_MODE_SHIFT           ((uint16)0x000DU)
/* Leave Debug Mode */
#define SBC_FS26_FS_EXIT_DBG_MODE_MASK       ((uint16)0x4000U)
#define SBC_FS26_FS_EXIT_DBG_MODE_SHIFT      ((uint16)0x000EU)
/* Test Mode Activation Status */
#define SBC_FS26_FS_TM_ACTIVE_MASK           ((uint16)0x8000U)
#define SBC_FS26_FS_TM_ACTIVE_SHIFT          ((uint16)0x000FU)

/* Debug entry */
#define SBC_FS26_FS_FS_STATES_DEBUG_ENTRY    (((uint16)0x0004U) << SBC_FS26_FS_FS_STATES_SHIFT)
/* Enable Monitoring */
#define SBC_FS26_FS_FS_STATES_MONITORING     (((uint16)0x0006U) << SBC_FS26_FS_FS_STATES_SHIFT)
/* RSTB Release */
#define SBC_FS26_FS_FS_STATES_RSTB_RELEASE   (((uint16)0x0008U) << SBC_FS26_FS_FS_STATES_SHIFT)
/* Init FS */
#define SBC_FS26_FS_FS_STATES_INIT_FS        (((uint16)0x0009U) << SBC_FS26_FS_FS_STATES_SHIFT)
/* Safety Outputs not released */
#define SBC_FS26_FS_FS_STATES_FS0B_ASSERT    (((uint16)0x000AU) << SBC_FS26_FS_FS_STATES_SHIFT)
/* Normal */
#define SBC_FS26_FS_FS_STATES_NORMAL_FS      (((uint16)0x000BU) << SBC_FS26_FS_FS_STATES_SHIFT)

/* No corruption detected in init registers (i.e. no mismatch between register/register_NOT) pair */
#define SBC_FS26_FS_REG_CORRUPT_NO_ERROR     (((uint16)0x0000U) << SBC_FS26_FS_REG_CORRUPT_SHIFT)
/* Data content corruption detected in init registers (i.e. mismatch between register/register_NOT) pair */
#define SBC_FS26_FS_REG_CORRUPT_ERROR        (((uint16)0x0001U) << SBC_FS26_FS_REG_CORRUPT_SHIFT)

/* No OTP content CRC error Detected */
#define SBC_FS26_FS_OTP_CORRUPT_NO_ERROR     (((uint16)0x0000U) << SBC_FS26_FS_OTP_CORRUPT_SHIFT)
/* OTP Content CRC error detected */
#define SBC_FS26_FS_OTP_CORRUPT_ERROR        (((uint16)0x0001U) << SBC_FS26_FS_OTP_CORRUPT_SHIFT)

/* Not in DEBUG MODE */
#define SBC_FS26_FS_DBG_MODE_NOT             (((uint16)0x0000U) << SBC_FS26_FS_DBG_MODE_SHIFT)
/* In DEBUG MODE */
#define SBC_FS26_FS_DBG_MODE_DEBUG           (((uint16)0x0001U) << SBC_FS26_FS_DBG_MODE_SHIFT)

/* No action */
#define SBC_FS26_FS_EXIT_DBG_MODE_NO_ACTION  (((uint16)0x0000U) << SBC_FS26_FS_EXIT_DBG_MODE_SHIFT)
/* Leave Debug mode */
#define SBC_FS26_FS_EXIT_DBG_MODE_LEAVE      (((uint16)0x0001U) << SBC_FS26_FS_EXIT_DBG_MODE_SHIFT)

/* Test mode is not activated */
#define SBC_FS26_FS_TM_ACTIVE_NOT_ACTIVE     (((uint16)0x0000U) << SBC_FS26_FS_TM_ACTIVE_SHIFT)
/* Test mode Activated */
#define SBC_FS26_FS_TM_ACTIVE_ACTIVE         (((uint16)0x0001U) << SBC_FS26_FS_TM_ACTIVE_SHIFT)

/******************************************************************************/
/* FS_LP_REQ - Type: RW                                                       */
/******************************************************************************/

#define SBC_FS26_FS_LP_REQ_ADDR              ((uint8)0x18U)
#define SBC_FS26_FS_LP_REQ_DEFAULT           ((uint16)0x0000U)

/* LOW power command */
#define SBC_FS26_FS_FS_LP_REQ_MASK           ((uint16)0x00FFU)
#define SBC_FS26_FS_FS_LP_REQ_SHIFT          ((uint16)0x0000U)

/* Wake up source */
#define SBC_FS26_FS_WU_SOURCE_MASK           ((uint16)0x0100U)
#define SBC_FS26_FS_WU_SOURCE_SHIFT          ((uint16)0x0008U)

/* Wake-up from POR or wake-up from LPOFF */
#define SBC_FS26_FS_WU_SOURCE_POR_LPOFF      (((uint16)0x0000U) << SBC_FS26_FS_WU_SOURCE_SHIFT)
/* Wake-up from STANDBY */
#define SBC_FS26_FS_WU_SOURCE_STANDBY        (((uint16)0x0001U) << SBC_FS26_FS_WU_SOURCE_SHIFT)
/* Transition to PRE LPOFF */
#define SBC_FS26_FS_FS_LP_REQ_PRE_LPOFF      (((uint16)0x00A5U) << SBC_FS26_FS_FS_LP_REQ_SHIFT)
/* Transition to FS go LPOFF */
#define SBC_FS26_FS_FS_LP_REQ_LPOFF          (((uint16)0x005AU) << SBC_FS26_FS_FS_LP_REQ_SHIFT)
/* Transition to PRE STDBY */
#define SBC_FS26_FS_FS_LP_REQ_PRE_STANDBY    (((uint16)0x00AAU) << SBC_FS26_FS_FS_LP_REQ_SHIFT)
/* Transition to FS go STANDBY */
#define SBC_FS26_FS_FS_LP_REQ_STANDBY        (((uint16)0x0055U) << SBC_FS26_FS_FS_LP_REQ_SHIFT)

/******************************************************************************/
/* FS_LDT_LPSEL - Type: RW                                                    */
/******************************************************************************/

#define SBC_FS26_FS_LDT_LPSEL_ADDR           ((uint8)0x19U)
#define SBC_FS26_FS_LDT_LPSEL_DEFAULT        ((uint16)0x0000U)

/* LOW power command */
#define SBC_FS26_FS_LDT_LPSEL_MASK           ((uint16)0x00FFU)
#define SBC_FS26_FS_LDT_LPSEL_SHIFT          ((uint16)0x0000U)

/* Transition to FS go LPOFF when M2FS_ldt_go_lp=1 */
#define SBC_FS26_FS_LDT_LPSEL_LPOFF          (((uint16)0x00A5U) << SBC_FS26_FS_LDT_LPSEL_SHIFT)
/* Transition to FS go STANDBY when M2FS_ldt_go_lp=1 */
#define SBC_FS26_FS_LDT_LPSEL_STANDBY        (((uint16)0x00AAU) << SBC_FS26_FS_LDT_LPSEL_SHIFT)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* CDD_SBC_FS26_REGS_H_ */

#ifdef __cplusplus
}
#endif

/** @} */
