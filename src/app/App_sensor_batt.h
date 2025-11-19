/*
 * App_Sensor_batt.h
 *
 *  Created on: 2023. 7. 20.
 *      Author: USER
 */
#pragma once
#include "../_global.h"

#include "../board/_include.h"
#include "../sensor/MC33772C/monitoring.h"


extern uint16_t g_measureCellV_Max, g_measureCellV_Min;
extern int32_t g_u32PrimeCurr;



/* R_SHUNT value in [uOhm].
 * RD33771CDSTEVB: Current measurement is not supported (ISENSE+ and ISENSE- are
 *                 grounded).
 * FRDM33771CSPEVB: ISENSE+ connected to X2-2, ISENSE- to X2-1. SHUNT resistor (R41)
                    is not populated on the board.
 * KIT33772CTPLEVB: ISENSE+ connected to J12-31, ISENSE- to J12-32. SHUNT resistor
                    is not populated on the board.
 * FRDM33772CSPEVB: ISENSE+ connected to J12-31, ISENSE- to J12-32. SHUNT resistor
                    is not populated on the board. */
#define RSHUNT 1000U/* swkim, set the value 100000U->1000U */
/*!
 * @brief Masks a register value and returns a raw measured value.
 *
 * This macro can be used only for MEAS_STACK, MEAS_CELLx, MEAS_ANx,
 * MEAS_VBG_DIAG_ADC1x and MEAS_IC_TEMP registers!
 *
 * @param reg Value from a measurement register (MEAS_STACK, MEAS_CELLx,
 *            MEAS_ANx, MEAS_IC_TEMP or MEAS_VBG_DIAG_ADC1x).
 */
#define APP_BCC_GET_MEAS_RAW(reg) \
    ((reg) & MC33771C_MEAS_STACK_MEAS_STACK_MASK)

/*!
 * @brief This macro calculates the measured current (in [mA]) from the SHUNT
 * resistance and from the content of MEAS_ISENSE1 and MEAS_ISENSE2 registers.
 *
 * Resolution of the measurement is (600/R_SHUNT) mA/LSB when R_SHUNT in [uOhm].
 *
 * @param rShunt  Resistance of Shunt resistor (in [uOhm]).
 * @param iSense1 Content of register MEAS_ISENSE1.
 * @param iSense2 Content of register MEAS_ISENSE2.
 *
 * @return ISENSE current in [mA]; int32_t type.
 */
#define APP_BCC_GET_ISENSE_AMP(rShunt, iSense1, iSense2) ( \
    (BCC_GET_ISENSE_RAW_SIGN(BCC_GET_ISENSE_RAW(iSense1, iSense2)) * 600) / (int32_t)(rShunt) \
)


/*!
 * @brief Converts a value of MEAS_CELLx, MEAS_ANx (absolute measurement),
 * MEAS_VBG_DIAG_ADC1x registers to [uV].
 *
 * Resolution of these registers is 152.58789 uV/LSB.
 * Result is in the range of 0 and 4 999 847 uV.
 *
 * Note: 78125/512 = 152.5878906 provides the best accuracy in 32b arithmetic
 * w/o any overflow. A logical shift speeds up the operation.
 *
 * @param reg Value of a measurement register.
 *
 * @return Converted value in [uV]; uint32_t type.
 */
#define APP_BCC_GET_VOLT(reg) \
    (((uint32_t)BCC_GET_MEAS_RAW(reg) * 78125U) >> 9)


/*!
 * @brief Converts a value of the MEAS_STACK register to [uV].
 *
 * Resolution of the register is 2.4414 mV/LSB.
 * Result is in the range of 0 and 80 000 000 uV.
 *
 * @param reg Value of the MEAS_STACK register.
 *
 * @return Converted value in [uV]; uint32_t type.
 */
#define APP_BCC_GET_STACK_VOLT(reg) \
    ((uint32_t)BCC_GET_MEAS_RAW(reg) * 24414U / 10U)


/*!
 * @brief Converts a value of the MEAS_IC_TEMP register to [�C].
 *
 * Resolution of the MEAS_IC_TEMP register is 0.032 Kelvin/LSB.
 *
 * @param reg Value of the MEAS_IC_TEMP register.
 *
 * @return Converted value in [�C] multiplied by 10
 *         (i.e. resolution of 0.1 �C); int32_t type.
 */
#define APP_BCC_GET_IC_TEMP_C(reg) \
    ((int16_t)((((int32_t)(BCC_GET_MEAS_RAW(reg))) * 32 - 273150) / 100))

/*******************************************************************************
 * Macros for conversion of the measurement results
 ******************************************************************************/

/*!
 * @brief Returns a 32 bit signed value of Coulomb counter composed from values
 * of registers COULOMB_CNT1 (higher part) and COULOMB_CNT2 (lower part).
 *
 * @param coulombCnt1 Content of register COULOMB_CNT1.
 * @param coulombCnt2 Content of register COULOMB_CNT2.
 */
#define BCC_GET_COULOMB_CNT(coulombCnt1, coulombCnt2) \
  ((int32_t)(((uint32_t)((coulombCnt1) & MC33771C_TH_COULOMB_CNT_MSB_TH_COULOMB_CNT_MSB_MASK) << 16U) | \
             ((uint32_t)(coulombCnt2) & MC33771C_TH_COULOMB_CNT_LSB_TH_COULOMB_CNT_LSB_MASK)))

void App_CellvMeasure(void);
void Sensor_CellvMeasure_Uart(void);

int32_t App_min_CellV_read(void);
int32_t App_max_CellV_read(void);
int16_t Sensor_CellvTemperatureMeasure(void);
void Temperature_Cell_measure(void);


int32_t App_CoulombCounting_read(void);

/*! @brief Measurements provided by battery cell controller.
 *
 * Note that MC33772C doesn't have MEAS_CELL7 - MEAS_CELL14 registers.
 * Function BCC_Meas_GetRawValues returns 0x0000 at these positions.
 */
/*========== Includes =======================================================*/

/*========== Macros and Definitions =========================================*/

/*========== Extern Constant and Variable Declarations ======================*/
/*  전류 적상 상태 */
typedef struct _CURRENT_STATUSt
{
	float sum_charge;
	float sum_discharge;
	float current;            /* 충전 +, 방전 - 이다. */
	E_CHARGE_STATUS  status;
}CURRENT_STATUSt;
extern CURRENT_STATUSt   g_Current;

extern void AppSensor_CurrentSumClear(void);

/*========== Extern Function Prototypes =====================================*/

/*========== Externalized Static Functions Prototypes (Unit Test) ===========*/


