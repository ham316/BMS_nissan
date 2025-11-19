/**
 * @file       MC33772C.h
 * @brief      Bmic SPI 관련
 * @author     HDC
 * @note
 * @date       2023.05.26
 * @change
 */
#pragma once
#include "../_global.h"

#include "./MC33772C/utils/nxp_console.h" /* PRINTF */
#include "./MC33772C/bcc/bcc.h"
#include "./MC33772C/common.h"
#include "./MC33772C/monitoring.h"
/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool MC33772C_Init(void);
void initMc33772c(status_t* error, bcc_status_t* bccError);
extern void MC33772C_Sleep(void);
extern void MC33772C_Wakeup(void);
extern void WKUP3_Mask_Set(uint8_t val);
extern void WKUP2_Mask_Set(uint8_t val);
extern void WKUP1_Mask_Set(uint8_t val);


//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_MC33772C(void);
#endif

