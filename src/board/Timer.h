/**
 * @file       Timer.h
 * @brief      Timer 관련
 * @author     HDC
 * @note
 * @date       2023.05.09 최초
 * @change
 *             2023.05.09
*/
#pragma once
#include "../_global.h"


/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define TIMER_PIT_INST0          0U
#define TIMER_PIT_INST0_CH0      0U

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool Timer_Init(void);


//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Timer(void);
#endif


