/**
 * @file       Bsp.h
 * @brief      기타 MCU 관련 관련
 * @author     HDC
 * @note
 * @date       2023.05.10 최초
 * @change
 *             2023.05.10
*/
#pragma once
#include "../_global.h"


/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool Bsp_Init(void);
extern void Bsp_McuReset(void);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Bsp(void);
#endif


