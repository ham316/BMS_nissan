/**
 * @file       Gpio.h
 * @brief      GPIO 관련
 * @author     HDC
 * @note
 * @date       2023.05.09 최초
 * @change
 *             2023.05.09
*/
#pragma once
#include "../_global.h"


/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define GPIO_EMIOS_ICU_INST          1U    //emios icu 1번 모듈


/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool Gpio_Init(void);

//extern void GpioSwitch_EnableAll(void);
//extern void GpioSwitch_DisableAll(void);

//############################################################# EIS 관련 GPIO
extern boolean GpioEis_GetSuccess(void);
extern boolean GpioEis_GetReady(void);
extern boolean GpioEis_GetBusy(void);
extern boolean GpioEis_GetStop(void);
extern boolean GpioEis_GetStart(void);
extern boolean GpioEis_GetEmg(void);
extern void GpioEis_SetStop(uint8 _value);
extern void GpioEis_SetStart(uint8 _value);
extern void GpioEis_SetEmg(uint8 _value);


extern void Gpio_BmicReset(uint8_t _value);
extern void Gpio_BmicCS(uint8_t _value);
extern void Gpio_KL30B_PC(uint8_t _value);
extern void Gpio_SbcCS(uint8_t _value);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Gpio(void);
#endif


