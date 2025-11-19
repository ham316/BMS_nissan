/**
 * @file       delayConfig.h
 * @brief      Delay 관련 설정
 * @author     HDC
 * @note
 * @date       2024.04.15
 * @change
*/
#pragma once
#include "../_common/_include.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
/* #### 코드 loop delay */
extern void Delay_us(uint32_t _us);

/* #### Driver delay */
extern void Delay_ms(uint32_t _ms);
extern void Delay_sec(uint32_t _sec);

/* #### OS delay */
extern void Wait_ms(uint32_t _ms);
extern void Wait_sec(uint32_t _sec);
extern void Wait_DelayEnable(void);   /* osKernelInitialize() 초기화 후 호출해주어야 한다. */

extern void YIELD(void);

