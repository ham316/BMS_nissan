#include "MC33772C.h"

#include "../board/SpiUser.h"
/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */

//++++++++++++++++++++++++
#include "./MC33772C/utils/nxp_console.h" /* PRINTF */
#include "./MC33772C/bcc/bcc.h"
#include "./MC33772C/common.h"
#include "./MC33772C/monitoring.h"

bcc_data_t g_bccData;


/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* Red on-board LED. */
#define RED_LED_PORT   PTD
#define RED_LED_PIN    15U

/* LPSPI_TX configuration. */
#define BCC_TX_LPSPI_DELAY_PCS_TO_SCLK         3U  /* 3us (f >= 1.75us) */
#define BCC_TX_LPSPI_DELAY_SCLK_TO_PCS         1U  /* 1us (g >= 0.60us) */
#define BCC_TX_LPSPI_DELAY_BETWEEN_TRANSFERS   5U  /* 5us (t_MCU_RES >= 4us) */

/*******************************************************************************
 * Initial BCC configuration
 ******************************************************************************/

/* Number of BCC configuration registers set during the initialization. */
#define MC33771C_INIT_CONF_REG_CNT     59U
#define MC33772C_INIT_CONF_REG_CNT     43U

/* Structure containing a register name and its address. */
typedef struct
{
    const uint8_t address;
    const uint16_t defaultVal;
    const uint16_t value;
} bcc_init_reg_t;

/* Initial configuration of Battery Cell Controller devices.
 * INIT: Initialized by the BCC driver.
 * SYS_CFG_GLOBAL, SYS_DIAG and TPL_CFG: Kept POR values. */
static const bcc_init_reg_t s_initRegsMc33771c[MC33771C_INIT_CONF_REG_CNT] = {
    {MC33771C_GPIO_CFG1_OFFSET, MC33771C_GPIO_CFG1_POR_VAL, MC33771C_GPIO_CFG1_VALUE},
    {MC33771C_GPIO_CFG2_OFFSET, MC33771C_GPIO_CFG2_POR_VAL, MC33771C_GPIO_CFG2_VALUE},
    {MC33771C_TH_ALL_CT_OFFSET, MC33771C_TH_ALL_CT_POR_VAL, MC33771C_TH_ALL_CT_VALUE},
    {MC33771C_TH_CT14_OFFSET, MC33771C_TH_CT14_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT13_OFFSET, MC33771C_TH_CT13_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT12_OFFSET, MC33771C_TH_CT12_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT11_OFFSET, MC33771C_TH_CT11_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT10_OFFSET, MC33771C_TH_CT10_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT9_OFFSET, MC33771C_TH_CT9_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT8_OFFSET, MC33771C_TH_CT8_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT7_OFFSET, MC33771C_TH_CT7_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT6_OFFSET, MC33771C_TH_CT6_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT5_OFFSET, MC33771C_TH_CT5_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT4_OFFSET, MC33771C_TH_CT4_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT3_OFFSET, MC33771C_TH_CT3_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT2_OFFSET, MC33771C_TH_CT2_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_CT1_OFFSET, MC33771C_TH_CT1_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33771C_TH_AN6_OT_OFFSET, MC33771C_TH_AN6_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33771C_TH_AN5_OT_OFFSET, MC33771C_TH_AN5_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33771C_TH_AN4_OT_OFFSET, MC33771C_TH_AN4_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33771C_TH_AN3_OT_OFFSET, MC33771C_TH_AN3_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33771C_TH_AN2_OT_OFFSET, MC33771C_TH_AN2_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33771C_TH_AN1_OT_OFFSET, MC33771C_TH_AN1_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33771C_TH_AN0_OT_OFFSET, MC33771C_TH_AN0_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33771C_TH_AN6_UT_OFFSET, MC33771C_TH_AN6_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33771C_TH_AN5_UT_OFFSET, MC33771C_TH_AN5_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33771C_TH_AN4_UT_OFFSET, MC33771C_TH_AN4_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33771C_TH_AN3_UT_OFFSET, MC33771C_TH_AN3_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33771C_TH_AN2_UT_OFFSET, MC33771C_TH_AN2_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33771C_TH_AN1_UT_OFFSET, MC33771C_TH_AN1_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33771C_TH_AN0_UT_OFFSET, MC33771C_TH_AN0_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33771C_TH_ISENSE_OC_OFFSET, MC33771C_TH_ISENSE_OC_POR_VAL, MC33771C_TH_ISENSE_OC_VALUE},
    {MC33771C_TH_COULOMB_CNT_MSB_OFFSET, MC33771C_TH_COULOMB_CNT_MSB_POR_VAL, MC33771C_TH_COULOMB_CNT_MSB_VALUE},
    {MC33771C_TH_COULOMB_CNT_LSB_OFFSET, MC33771C_TH_COULOMB_CNT_LSB_POR_VAL, MC33771C_TH_COULOMB_CNT_LSB_VALUE},
    {MC33771C_CB1_CFG_OFFSET, MC33771C_CB1_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB2_CFG_OFFSET, MC33771C_CB2_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB3_CFG_OFFSET, MC33771C_CB3_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB4_CFG_OFFSET, MC33771C_CB4_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB5_CFG_OFFSET, MC33771C_CB5_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB6_CFG_OFFSET, MC33771C_CB6_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB7_CFG_OFFSET, MC33771C_CB7_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB8_CFG_OFFSET, MC33771C_CB8_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB9_CFG_OFFSET, MC33771C_CB9_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB10_CFG_OFFSET, MC33771C_CB10_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB11_CFG_OFFSET, MC33771C_CB11_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB12_CFG_OFFSET, MC33771C_CB12_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB13_CFG_OFFSET, MC33771C_CB13_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_CB14_CFG_OFFSET, MC33771C_CB14_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33771C_OV_UV_EN_OFFSET, MC33771C_OV_UV_EN_POR_VAL, MC33771C_OV_UV_EN_VALUE},
    {MC33771C_SYS_CFG1_OFFSET, MC33771C_SYS_CFG1_POR_VAL, MC33771C_SYS_CFG1_VALUE},
    {MC33771C_SYS_CFG2_OFFSET, MC33771C_SYS_CFG2_POR_VAL, MC33771C_SYS_CFG2_VALUE},
    {MC33771C_ADC_CFG_OFFSET, MC33771C_ADC_CFG_POR_VAL, MC33771C_ADC_CFG_VALUE},
    {MC33771C_ADC2_OFFSET_COMP_OFFSET, MC33771C_ADC2_OFFSET_COMP_POR_VAL, MC33771C_ADC2_OFFSET_COMP_VALUE},
    {MC33771C_FAULT_MASK1_OFFSET, MC33771C_FAULT_MASK1_POR_VAL, MC33771C_FAULT_MASK1_VALUE},
    {MC33771C_FAULT_MASK2_OFFSET, MC33771C_FAULT_MASK2_POR_VAL, MC33771C_FAULT_MASK2_VALUE},
    {MC33771C_FAULT_MASK3_OFFSET, MC33771C_FAULT_MASK3_POR_VAL, MC33771C_FAULT_MASK3_VALUE},
    {MC33771C_WAKEUP_MASK1_OFFSET, MC33771C_WAKEUP_MASK1_POR_VAL, MC33771C_WAKEUP_MASK1_VALUE},
    {MC33771C_WAKEUP_MASK2_OFFSET, MC33771C_WAKEUP_MASK2_POR_VAL, MC33771C_WAKEUP_MASK2_VALUE},
    {MC33771C_WAKEUP_MASK3_OFFSET, MC33771C_WAKEUP_MASK3_POR_VAL, MC33771C_WAKEUP_MASK3_VALUE},
};

static const bcc_init_reg_t s_initRegsMc33772c[MC33772C_INIT_CONF_REG_CNT] = {
    {MC33772C_GPIO_CFG1_OFFSET, MC33772C_GPIO_CFG1_POR_VAL, MC33772C_GPIO_CFG1_VALUE},
    {MC33772C_GPIO_CFG2_OFFSET, MC33772C_GPIO_CFG2_POR_VAL, MC33771C_GPIO_CFG2_VALUE},
    {MC33772C_TH_ALL_CT_OFFSET, MC33772C_TH_ALL_CT_POR_VAL, MC33771C_TH_ALL_CT_VALUE},
    {MC33772C_TH_CT6_OFFSET, MC33772C_TH_CT6_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33772C_TH_CT5_OFFSET, MC33772C_TH_CT5_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33772C_TH_CT4_OFFSET, MC33772C_TH_CT4_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33772C_TH_CT3_OFFSET, MC33772C_TH_CT3_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33772C_TH_CT2_OFFSET, MC33772C_TH_CT2_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33772C_TH_CT1_OFFSET, MC33772C_TH_CT1_POR_VAL, MC33771C_TH_CTX_VALUE},
    {MC33772C_TH_AN6_OT_OFFSET, MC33772C_TH_AN6_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33772C_TH_AN5_OT_OFFSET, MC33772C_TH_AN5_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33772C_TH_AN4_OT_OFFSET, MC33772C_TH_AN4_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33772C_TH_AN3_OT_OFFSET, MC33772C_TH_AN3_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33772C_TH_AN2_OT_OFFSET, MC33772C_TH_AN2_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33772C_TH_AN1_OT_OFFSET, MC33772C_TH_AN1_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33772C_TH_AN0_OT_OFFSET, MC33772C_TH_AN0_OT_POR_VAL, MC33771C_TH_ANX_OT_VALUE},
    {MC33772C_TH_AN6_UT_OFFSET, MC33772C_TH_AN6_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33772C_TH_AN5_UT_OFFSET, MC33772C_TH_AN5_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33772C_TH_AN4_UT_OFFSET, MC33772C_TH_AN4_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33772C_TH_AN3_UT_OFFSET, MC33772C_TH_AN3_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33772C_TH_AN2_UT_OFFSET, MC33772C_TH_AN2_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33772C_TH_AN1_UT_OFFSET, MC33772C_TH_AN1_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33772C_TH_AN0_UT_OFFSET, MC33772C_TH_AN0_UT_POR_VAL, MC33771C_TH_ANX_UT_VALUE},
    {MC33772C_TH_ISENSE_OC_OFFSET, MC33772C_TH_ISENSE_OC_POR_VAL, MC33771C_TH_ISENSE_OC_VALUE},
    {MC33772C_TH_COULOMB_CNT_MSB_OFFSET, MC33772C_TH_COULOMB_CNT_MSB_POR_VAL, MC33771C_TH_COULOMB_CNT_MSB_VALUE},
    {MC33772C_TH_COULOMB_CNT_LSB_OFFSET, MC33772C_TH_COULOMB_CNT_LSB_POR_VAL, MC33771C_TH_COULOMB_CNT_LSB_VALUE},
    {MC33772C_CB1_CFG_OFFSET, MC33772C_CB1_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33772C_CB2_CFG_OFFSET, MC33772C_CB2_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33772C_CB3_CFG_OFFSET, MC33772C_CB3_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33772C_CB4_CFG_OFFSET, MC33772C_CB4_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33772C_CB5_CFG_OFFSET, MC33772C_CB5_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33772C_CB6_CFG_OFFSET, MC33772C_CB6_CFG_POR_VAL, MC33771C_CBX_CFG_VALUE},
    {MC33772C_OV_UV_EN_OFFSET, MC33772C_OV_UV_EN_POR_VAL, MC33772C_OV_UV_EN_VALUE},
    {MC33772C_SYS_CFG1_OFFSET, MC33772C_SYS_CFG1_POR_VAL, MC33772C_SYS_CFG1_VALUE},
    {MC33772C_SYS_CFG2_OFFSET, MC33772C_SYS_CFG2_POR_VAL, MC33771C_SYS_CFG2_VALUE},
    {MC33772C_ADC_CFG_OFFSET, MC33772C_ADC_CFG_POR_VAL, MC33771C_ADC_CFG_VALUE},
    {MC33772C_ADC2_OFFSET_COMP_OFFSET, MC33772C_ADC2_OFFSET_COMP_POR_VAL, MC33771C_ADC2_OFFSET_COMP_VALUE},
    {MC33772C_FAULT_MASK1_OFFSET, MC33772C_FAULT_MASK1_POR_VAL, MC33771C_FAULT_MASK1_VALUE},
    {MC33772C_FAULT_MASK2_OFFSET, MC33772C_FAULT_MASK2_POR_VAL, MC33771C_FAULT_MASK2_VALUE},
    {MC33772C_FAULT_MASK3_OFFSET, MC33772C_FAULT_MASK3_POR_VAL, MC33772C_FAULT_MASK3_VALUE},
    {MC33772C_WAKEUP_MASK1_OFFSET, MC33772C_WAKEUP_MASK1_POR_VAL, MC33771C_WAKEUP_MASK1_VALUE},
    {MC33772C_WAKEUP_MASK2_OFFSET, MC33772C_WAKEUP_MASK2_POR_VAL, MC33771C_WAKEUP_MASK2_VALUE},
    {MC33772C_WAKEUP_MASK3_OFFSET, MC33772C_WAKEUP_MASK3_POR_VAL, MC33772C_WAKEUP_MASK3_VALUE},
};

/*******************************************************************************
 * Function prototypes
 ******************************************************************************/

static bcc_status_t initRegisters(void);
static bcc_status_t clearFaultRegs(void);
static void initDemo(status_t* error, bcc_status_t* bccError);
static bcc_status_t startApp(void);
//static bcc_status_t WKUP1_Mask_Set(uint8_t val);
//static bcc_status_t WKUP2_Mask_Set(uint8_t val);
//static bcc_status_t WKUP3_Mask_Set(uint8_t val);


static bcc_status_t initRegisters(void)
{
    uint8_t cid, i;
    bcc_status_t status;

    for (cid = 1; cid <= g_bccData.drvConfig.devicesCnt; cid++)
    {
        if (g_bccData.drvConfig.device[cid - 1] == BCC_DEVICE_MC33771C)
        {
            for (i = 0; i < MC33771C_INIT_CONF_REG_CNT; i++)
            {
                if (s_initRegsMc33771c[i].value != s_initRegsMc33771c[i].defaultVal)
                {
                    status = BCC_Reg_Write(&g_bccData.drvConfig, (bcc_cid_t)cid,
                            s_initRegsMc33771c[i].address, s_initRegsMc33771c[i].value);
                    if (status != BCC_STATUS_SUCCESS)
                    {
                        return status;
                    }
                }
            }
        }
        else
        {
            for (i = 0; i < MC33772C_INIT_CONF_REG_CNT; i++)
            {
                if (s_initRegsMc33772c[i].value != s_initRegsMc33772c[i].defaultVal)
                {
                    status = BCC_Reg_Write(&g_bccData.drvConfig, (bcc_cid_t)cid,
                            s_initRegsMc33772c[i].address, s_initRegsMc33772c[i].value);
                    if (status != BCC_STATUS_SUCCESS)
                    {
                        return status;
                    }
                }
            }
        }
    }

    return BCC_STATUS_SUCCESS;
}
//static bcc_status_t WKUP1_Mask_Set(uint8_t val)
extern void WKUP1_Mask_Set(uint8_t val)
{
	uint8_t cid;
	bcc_status_t status;
	uint16_t mask=0;;

//	if(val==TRUE){mask=0x1U;}else{ mask = 0x0U;}
	if(val==TRUE){mask=0xFFFF;}else{ mask = 0x0000;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_CT_UV_FLT_MASK_0_F_MASK,
			MC33772C_WAKEUP_MASK1_CT_UV_FLT_MASK_0_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_CT_OV_FLT_MASK_1_F_MASK,
			MC33772C_WAKEUP_MASK1_CT_OV_FLT_MASK_1_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_AN_UT_FLT_MASK_2_F_MASK,
			MC33772C_WAKEUP_MASK1_AN_UT_FLT_MASK_2_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_AN_OT_FLT_MASK_3_F_MASK,
			MC33772C_WAKEUP_MASK1_AN_OT_FLT_MASK_3_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_IS_OC_FLT_MASK_4_F_MASK,
			MC33772C_WAKEUP_MASK1_IS_OC_FLT_MASK_4_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_GPIO0_WUP_FLT_MASK_7_F_MASK,
			MC33772C_WAKEUP_MASK1_GPIO0_WUP_FLT_MASK_7_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_VPWR_LV_FLT_MASK_11_F_MASK,
			MC33772C_WAKEUP_MASK1_VPWR_LV_FLT_MASK_11_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK1_OFFSET,
			MC33772C_WAKEUP_MASK1_VPWR_OV_FLT_MASK_12_F_MASK,
			MC33772C_WAKEUP_MASK1_VPWR_OV_FLT_MASK_12_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_FAULT_MASK1_OFFSET,
			MC33772C_FAULT_MASK1_CSB_WUP_FLT_MASK_8_F_MASK,
			MC33772C_FAULT_MASK1_CSB_WUP_FLT_MASK_8_F(MC33772C_FAULT_MASK1_GPIO0_WUP_FLT_MASK_7_F_MASKED_ENUM_VAL));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_FAULT_MASK1_OFFSET,
			MC33772C_FAULT_MASK1_GPIO0_WUP_FLT_MASK_7_F_MASK,
			MC33772C_FAULT_MASK1_GPIO0_WUP_FLT_MASK_7_F(MC33772C_FAULT_MASK1_GPIO0_WUP_FLT_MASK_7_F_MASKED_ENUM_VAL));
	if (status != BCC_STATUS_SUCCESS){return status;}
//	return BCC_STATUS_SUCCESS;
}

//static bcc_status_t WKUP2_Mask_Set(uint8_t val)
extern void WKUP2_Mask_Set(uint8_t val)
{
	uint8_t cid;
	bcc_status_t status;
	uint16_t mask;

//	if(val==TRUE){mask=0x1U;}else{ mask = 0x0U;}
	if(val==TRUE){mask=0xFFFF;}else{ mask = 0x0000;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_DED_ERR_FLT_MASK_1_F_MASK,
			MC33772C_WAKEUP_MASK2_DED_ERR_FLT_MASK_1_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_OSC_ERR_FLT_MASK_2_F_MASK,
			MC33772C_WAKEUP_MASK2_OSC_ERR_FLT_MASK_2_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_CB_SHORT_FLT_MASK_4_F_MASK,
			MC33772C_WAKEUP_MASK2_CB_SHORT_FLT_MASK_4_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_GPIO_SHORT_FLT_MASK_5_F_MASK,
			MC33772C_WAKEUP_MASK2_GPIO_SHORT_FLT_MASK_5_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_IC_TSD_FLT_MASK_8_F_MASK,
			MC33772C_WAKEUP_MASK2_IC_TSD_FLT_MASK_8_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_GND_LOSS_FLT_MASK_9_F_MASK,
			MC33772C_WAKEUP_MASK2_GND_LOSS_FLT_MASK_9_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_ADC1_A_FLT_MASK_10_F_MASK,
			MC33772C_WAKEUP_MASK2_ADC1_A_FLT_MASK_10_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_ADC1_B_FLT_MASK_11_F_MASK,
			MC33772C_WAKEUP_MASK2_ADC1_B_FLT_MASK_11_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_VANA_UV_FLT_MASK_12_F_MASK,
			MC33772C_WAKEUP_MASK2_VANA_UV_FLT_MASK_12_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_VANA_OV_FLT_MASK_13_F_MASK,
			MC33772C_WAKEUP_MASK2_VANA_OV_FLT_MASK_13_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_VCOM_UV_FLT_MASK_14_F_MASK,
			MC33772C_WAKEUP_MASK2_VCOM_UV_FLT_MASK_14_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK2_OFFSET,
			MC33772C_WAKEUP_MASK2_VCOM_OV_FLT_MASK_15_F_MASK,
			MC33772C_WAKEUP_MASK2_VCOM_OV_FLT_MASK_15_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}
//	return BCC_STATUS_SUCCESS;
}

//static bcc_status_t WKUP3_Mask_Set(uint8_t val)
extern void WKUP3_Mask_Set(uint8_t val)
{
	uint8_t cid;
	bcc_status_t status;
	uint16_t mask;

//	if(val==TRUE){mask=0x1U;}else{ mask = 0x0U;}
	if(val==TRUE){mask=0xFFFF;}else{ mask = 0x0000;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_EOT_CB1_MASK_0_F_MASK,
			MC33772C_WAKEUP_MASK3_EOT_CB1_MASK_0_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_EOT_CB2_MASK_1_F_MASK,
			MC33772C_WAKEUP_MASK3_EOT_CB2_MASK_1_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_EOT_CB3_MASK_2_F_MASK,
			MC33772C_WAKEUP_MASK3_EOT_CB3_MASK_2_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_EOT_CB4_MASK_3_F_MASK,
			MC33772C_WAKEUP_MASK3_EOT_CB4_MASK_3_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_EOT_CB5_MASK_4_F_MASK,
			MC33772C_WAKEUP_MASK3_EOT_CB5_MASK_4_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_EOT_CB6_MASK_5_F_MASK,
			MC33772C_WAKEUP_MASK3_EOT_CB6_MASK_5_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_VCP_UV_MASK_13_F_MASK,
			MC33772C_WAKEUP_MASK3_VCP_UV_MASK_13_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}

	status = BCC_Reg_Update(&g_bccData.drvConfig, BCC_CID_DEV1,
			MC33772C_WAKEUP_MASK3_OFFSET,
			MC33772C_WAKEUP_MASK3_CC_OVR_FLT_MASK_15_F_MASK,
			MC33772C_WAKEUP_MASK3_CC_OVR_FLT_MASK_15_F(mask));
	if (status != BCC_STATUS_SUCCESS){return status;}
//	return BCC_STATUS_SUCCESS;
}

static bcc_status_t clearFaultRegs()
{
    uint8_t cid;
    bcc_status_t status;

    for (cid = 1; cid <= g_bccData.drvConfig.devicesCnt; cid++)
    {
        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_CELL_OV);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_CELL_UV);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_CB_OPEN);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_CB_SHORT);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_GPIO_STATUS);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_AN_OT_UT);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_GPIO_SHORT);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_COMM);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_FAULT1);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_FAULT2);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }

        status = BCC_Fault_ClearStatus(&g_bccData.drvConfig, (bcc_cid_t)cid, BCC_FS_FAULT3);
        if (status != BCC_STATUS_SUCCESS)
        {
            return status;
        }
    }

    return BCC_STATUS_SUCCESS;
}

void initDemo(status_t* error, bcc_status_t* bccError)
{
    ntc_config_t ntcConfig;

    g_bccData.drvConfig.drvInstance = 0U;
    g_bccData.drvConfig.commMode = BCC_MODE_SPI;
    g_bccData.drvConfig.devicesCnt = 1U;
    g_bccData.drvConfig.device[0] = BCC_DEVICE_MC33772C;
//	g_bccData.drvConfig.cellCnt[0] = 6U;
    g_bccData.drvConfig.cellCnt[0] = 4U;

    /* Precalculate NTC look up table for fast temperature measurement. */
    ntcConfig.rntc = 6800U;               /* NTC pull-up 6.8kOhm */
    ntcConfig.refTemp = 25U;              /* NTC resistance 10kOhm at 25 degC */
    ntcConfig.refRes = 10000U;            /* NTC resistance 10kOhm at 25 degC */
    ntcConfig.beta = 3900U;
    fillNtcTable(&ntcConfig);

    /* Initialize BCC device. */
    *bccError = BCC_Init(&g_bccData.drvConfig);
    if (*bccError != BCC_STATUS_SUCCESS)
    {
        return;
    }

    /* Initialize BCC device registers. */
    *bccError = initRegisters();
    if (*bccError != BCC_STATUS_SUCCESS)
    {
        return;
    }

    /* Clear fault registers. */
    *bccError = clearFaultRegs();
}

void initMc33772c(status_t* error, bcc_status_t* bccError)
{
    ntc_config_t ntcConfig;

    g_bccData.drvConfig.drvInstance = 0U;
    g_bccData.drvConfig.commMode = BCC_MODE_SPI;
    g_bccData.drvConfig.devicesCnt = 1U;
    g_bccData.drvConfig.device[0] = BCC_DEVICE_MC33772C;
//	g_bccData.drvConfig.cellCnt[0] = 6U;
    g_bccData.drvConfig.cellCnt[0] = 4U;

    /* Precalculate NTC look up table for fast temperature measurement. */
    ntcConfig.rntc = 6800U;               /* NTC pull-up 6.8kOhm */
    ntcConfig.refTemp = 25U;              /* NTC resistance 10kOhm at 25 degC */
    ntcConfig.refRes = 10000U;            /* NTC resistance 10kOhm at 25 degC */
    ntcConfig.beta = 3900U;
    fillNtcTable(&ntcConfig);

    /* Initialize BCC device. */
    *bccError = BCC_Init(&g_bccData.drvConfig);
    if (*bccError != BCC_STATUS_SUCCESS)
    {
        return;
    }

    /* Initialize BCC device registers. */
    *bccError = initRegisters();
    if (*bccError != BCC_STATUS_SUCCESS)
    {
        return;
    }

    /* Clear fault registers. */
    *bccError = clearFaultRegs();
}

static bcc_status_t startApp(void)
{
    uint8_t cid;
    bcc_status_t error;

    for (cid = BCC_CID_DEV1; cid <= g_bccData.drvConfig.devicesCnt; cid++)
    {
        /* Send NOP command to all nodes in order to prevent communication timeout. */
        sendNops();

        /* Print values of the configurable registers. */
        if ((error = printInitialSettings(cid)) != BCC_STATUS_SUCCESS)
        {
            return error;
        }

        /* Send NOP command to all nodes in order to prevent communication timeout. */
        sendNops();

        /* Do a measurement and print the measured values. */
        if ((error = doMeasurements(cid)) != BCC_STATUS_SUCCESS)
        {
            return error;
        }

        /* Send NOP command to all nodes in order to prevent communication timeout. */
        sendNops();

        /* Print content of the fault registers. */
        if ((error = printFaultRegisters(cid)) != BCC_STATUS_SUCCESS)
        {
            return error;
        }
    }

    /* Send NOP command to all nodes in order to prevent communication timeout. */
    sendNops();

    return BCC_STATUS_SUCCESS;
}

/*
bcc_status_t measurement_protection(uint32 _delay, uint8_t cid)
{
    uint16_t measurements[BCC_MEAS_CNT];
    bcc_status_t error;

    if ((error = getMeasurements(cid, measurements)) != BCC_STATUS_SUCCESS)
    {
        return error;
    }

    printMeasResults(measurements, cid);

    Delay_ms(_delay);

    return BCC_STATUS_SUCCESS;
}

*/
//
//static bcc_status_t startApp(void)
//{
//    uint8_t cid;
//    bcc_status_t error;
//
//    for (cid = BCC_CID_DEV1; cid <= g_bccData.drvConfig.devicesCnt; cid++)
//    {
//        /* Send NOP command to all nodes in order to prevent communication timeout. */
//        sendNops();
//
//        /* Print values of the configurable registers. */
//        if ((error = printInitialSettings(cid)) != BCC_STATUS_SUCCESS)
//        {
//            return error;
//        }
//
//        /* Send NOP command to all nodes in order to prevent communication timeout. */
//        sendNops();
//
//        /* Do a measurement and print the measured values. */
//        if ((error = doMeasurements(cid)) != BCC_STATUS_SUCCESS)
//        {
//            return error;
//        }
//
//        /* Send NOP command to all nodes in order to prevent communication timeout. */
//        sendNops();
//
//        /* Print content of the fault registers. */
//        if ((error = printFaultRegisters(cid)) != BCC_STATUS_SUCCESS)
//        {
//            return error;
//        }
//    }
//
//    /* Send NOP command to all nodes in order to prevent communication timeout. */
//    sendNops();
//
//    return BCC_STATUS_SUCCESS;
//}

/* ------------------------------------------------------------------------ 占쎄땀?占쏙옙占쎈맙占쎈땾 占쎄퐨占쎈섧, HW占쎌삺占쎌젟占쎌벥 (IRQ 占쎈쾻....) */

/* ------------------------------------------------------------------------ 占쎈맙占쎈땾 占쎌젟占쎌벥 (static, extern 占쎄문占쎌셽占쎈릭筌욑옙 筌띾Þ占�? */
extern bool MC33772C_Init(void)
{
	static uint8_t singletone = false;
	if( !singletone )
	{
		singletone = true;
	}


	status_t error_s;
	bcc_status_t bccError;

	initDemo(&error_s, &bccError);
	if (error_s != E_OK)
	{
//		mprint("%s", "\t An error_s occurred during initialization of MCU peripherals.\r\n");
	}
	else if (bccError != BCC_STATUS_SUCCESS)
	{
//		mprint("\t An error_s occurred during BCC initialization: (0x%04x)\r\n", bccError);
	}
	else
	{

//		mprint("%s", "------------- BEGIN ---------------\r\n");

		if ((bccError = startApp()) != BCC_STATUS_SUCCESS)
		{
//			mprint("An error occurred (0x%04x) \r\n)", bccError);
		}

		bccError = BCC_Sleep(&g_bccData.drvConfig);
		if (bccError != BCC_STATUS_SUCCESS)
		{
//			mprint("SLEEP (0x%04x) \r\n)", bccError);
		}

//		mprint("%s", "-------------- END ----------------\r\n");
	}

	return true;
}

extern void MC33772C_Sleep(void)
{
	bcc_status_t bccError;

// BMIC Sleep command
	BCC_Sleep(&g_bccData.drvConfig);
}
extern void MC33772C_Wakeup(void)
{
	bcc_status_t bccError;

// BMIC Wake up command
	BCC_WakeUp(&g_bccData.drvConfig);
}
/* ------------------------------------------------------------------------ 占쎈맙占쎈땾 占쎌젟占쎌벥 (static, extern 占쎄문占쎌셽占쎈릭筌욑옙 筌띾Þ占�? */
/*
extern bool MC33772C_Init(void)
{
	static uint8_t singletone = false;
	if( !singletone )
	{
		singletone = true;
	}


	status_t error_s;
	bcc_status_t bccError;

	initDemo(&error_s, &bccError);
	if (error_s != E_OK)
	{
		mprint("%s", "\t An error_s occurred during initialization of MCU peripherals.\r\n");
	}
	else if (bccError != BCC_STATUS_SUCCESS)
	{
		mprint("\t An error_s occurred during BCC initialization: (0x%04x)\r\n", bccError);
	}
	else
	{
		mprint("%s", "------------- BEGIN ---------------\r\n");

		if ((bccError = startApp()) != BCC_STATUS_SUCCESS)
		{
			mprint("An error occurred (0x%04x) \r\n)", bccError);
		}

		bccError = BCC_Sleep(&g_bccData.drvConfig);
		if (bccError != BCC_STATUS_SUCCESS)
		{
			mprint("SLEEP (0x%04x) \r\n)", bccError);
		}

		mprint("%s", "-------------- END ----------------\r\n");
	}

	return true;
}
*/
//#############################################################
/* ------------------------------------------------------------------------ 占쎈탵甕곌쑨??獄쏉옙 占쎈�믭옙?占쏙옙??占쎈맙占쎈땾占쎈굶 */
#ifdef PRINT_MANAGER
extern char MNG_MC33772C(void) {
    char key = 'M';
    _Bool cellbalancingfunction = false;

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "# cmd    > 1:init      2:measure      3:cell balancing Number Setting  \r\n");
                mprint("%s", "# cmd    > 4:Cell balancing On/Off  6:sleep     7:wakeup   8:send spi  \r\n");
                mprint("%s", "# measure> A: loop read 1s [exit:'x']                                  \r\n");
                mprint("%s", "# measure> B: loop read & protection 10ms [print:'p' exit:'x']         \r\n");
                mprint("%s", "# \r\n---------------------- M: Menu   X: Exit ----------------------- \r\n");
            } break;

			//#####
            case 'A':
				while (!DUart_IsRxChar('x'))
				{
					status_t error_s;
					if ((error_s = doMeasurements(1)) != BCC_STATUS_SUCCESS)
					{
						mprint("%s", "\t ERROR \r\n");
					}
					else
					{
						mprint("%s", "\t OK \r\n");
					}
					Delay_ms(990);
				}
				break;
            case 'B':
				while (!DUart_IsRxChar('x'))
				{
					status_t error_s;

//					if ((error_s = measurement_protection(9, 1)) != BCC_STATUS_SUCCESS)
//					{
//						mprint("%s", "\t ERROR \r\n");
//					}
//					else
//					{
//						if(DUart_IsRxChar('p'))
//						{
//							if ((error_s = doMeasurements(1)) != BCC_STATUS_SUCCESS)
//							{
//								mprint("%s", "\t ERROR \r\n");
//							}
//							else
//							{
//
//							}
//						}
//						else
//						{
//
//						}
//
//					}
					Delay_ms(9);
				}
				break;

			//####
            case '5': break;
            case '6':
				{
					bcc_status_t bccError;
					bccError = BCC_Sleep(&g_bccData.drvConfig);
					if (bccError != BCC_STATUS_SUCCESS)
					{
						mprint("\t ERROR sleep (0x%04x) \r\n)", bccError);
					}
					else
					{
						mprint("%s", "\t sleep OK \r\n");
					}
				}
            	break;
            case '7':
				{
					BCC_WakeUp(&g_bccData.drvConfig);
					mprint("%s", "\t wakeup \r\n");
				}
            	break;
            case '8':
				{
					uint8_t tx[8] = {0x11, 0x01, 0x89, 0x01, 0x3, 0x0, 0x26, 0x0};
					uint8_t rx[8];
					memset(rx, 0x00, 8);
					Spi1_Send(tx, rx);

					Print_StringHex(tx, 8, "### TX");
					Print_StringHex(rx, 8, "### RX");

				}
				break;

            //#####
            case '2':
				{
					status_t error_s;

					if ((error_s = doMeasurements(1)) != BCC_STATUS_SUCCESS)
					{
						mprint("%s", "\t ERROR \r\n");
					}
					else
					{
						mprint("%s", "\t OK \r\n");
					}
				}
				break;

            case '1':
				{
					status_t error_s;
					bcc_status_t bccError;

					initDemo(&error_s, &bccError);
					if (error_s != E_OK)
					{
						mprint("%s", "\t An error_s occurred during initialization of MCU peripherals.\r\n");
					}
					else if (bccError != BCC_STATUS_SUCCESS)
					{
						mprint("\t An error_s occurred during BCC initialization: (0x%04x)\r\n", bccError);
					}
					else
					{
						mprint("%s", "------------- BEGIN ---------------\r\n");

						if ((bccError = startApp()) != BCC_STATUS_SUCCESS)
						{
							mprint("An error occurred (0x%04x) \r\n)", bccError);
						}

						bccError = BCC_Sleep(&g_bccData.drvConfig);
						if (bccError != BCC_STATUS_SUCCESS)
						{
							mprint("SLEEP (0x%04x) \r\n)", bccError);
						}

						mprint("%s", "-------------- END ----------------\r\n");
					}
				}
            	break;

            case '3':
				{
					bcc_status_t bccError;
					char select_cellnumber = '0';
					uint8 balancing_cellnumber = 0;

					do{
						mprint("%s", "Select Cell Number(1 ~ 6)> ");
						select_cellnumber = DUart_WaitCharBlocking();
						balancing_cellnumber = select_cellnumber - '0';
					}while(balancing_cellnumber>6);

					mprint("%c \r\n", select_cellnumber);

					if ((bccError = BCC_CB_SetIndividual(&g_bccData.drvConfig, BCC_CID_DEV1,(balancing_cellnumber-1), true,5)) != BCC_STATUS_SUCCESS)
					{
						mprint("%s", "\t ERROR \r\n");
					}
					else
					{
						mprint("%s", "\t OK \r\n");
					}

				}
            break;

            case '4':
            {
            	bcc_status_t bccError;

            	if(cellbalancingfunction == false){
    				if ((bccError = BCC_CB_Enable(&g_bccData.drvConfig, BCC_CID_DEV1, true)) != BCC_STATUS_SUCCESS)
    				{
    					mprint("%s", "\t ERROR \r\n");
    				}
    				else
    				{
    					mprint("%s", "\t Cell Balancing Enable OK \r\n");
    				}
    				cellbalancingfunction = true;
            	}
            	else
            	{
    				if ((bccError = BCC_CB_Enable(&g_bccData.drvConfig, BCC_CID_DEV1, false)) != BCC_STATUS_SUCCESS)
    				{
    					mprint("%s", "\t ERROR \r\n");
    				}
    				else
    				{
    					mprint("%s", "\t Cell Balancing Disable OK \r\n");
    				}
    				cellbalancingfunction = false;
            	}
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
