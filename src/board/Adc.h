/**
 * @file       Adc.h
 * @brief      ADC 관련
 * @author     HDC
 * @note
 * @date       2023.05.08
 * @change
 *             2023.05.08
*/
#pragma once
#include "../_global.h"

#define ADC_MAX_CH 10


#define ADC_CH_VAR_RESISTOR         34U
#define ADC_CH_CSO1_2ED2410         3U
#define ADC_CH_TMPO_2ED2410         2U
#define ADC_CH_KL30B                44U
#define ADC_CH_KL30                 45U

#define ADC_MAX_CH 					10
#define ADC_CHNNEL_0 				0
#define ADC_CHNNEL_1 				1

#define ADC_IDX_FET_TEMPERATURE      0U//FET temperature sensor..-> direct read
#define ADC_IDX_CSO1_2ED2410         1U
#define ADC_IDX_TMPO_2ED2410         2U//FET driver Temperature..-> from 2410
#define ADC_IDX_KL30B                3U
#define ADC_IDX_KL30                 4U
/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool Adc_Init(uint8_t _inst);


extern uint16 g_measureAnalog[ADC_MAX_CH];

void Adc0EndNormal_Callback(void);
void Adc1EndNormal_Callback(void);

void ADC_Read(void);
//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Adc(void);
#endif


