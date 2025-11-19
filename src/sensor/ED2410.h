/*
 * 2ED2410.h
 *
 *  Created on: 2023. 7. 11.
 *      Author: HANTA
 */

#pragma once
#include "../_global.h"
#include "../board/SpiUser.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */

extern bool ED2410_Init(void);



/* ############################################################# */
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_ED2410(void);
#endif


