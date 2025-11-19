/**
 * @file       Led.h
 * @brief      Led 관련
 * @author     HDC
 * @note
 * @date       2023.04.19 최초
 * @change
*/
#pragma once
#include "../_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
typedef enum _E_LED
{
	E_LED_GREEN = 0,
	E_LED_BLUE,
	E_LED_ALL
}E_LED;

#define LED_SHORT   500
#define LED_LONG    1000

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern void Led_Init(void);
extern void Led_Sleep(void);
extern void Led_Toggle(E_LED _kind);
extern void Led_OnOff(E_LED _kind, bool _ison);
extern void Led_Blank(E_LED _kind, uint16_t _interval, int16_t _count);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Led(void);
#endif


