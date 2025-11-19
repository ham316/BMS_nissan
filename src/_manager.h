/**
 * @file       _manager.h
 * @brief      콘솔 명령 제어 및 테스트
 * @author     HDC
 * @note
 * @date       2021.12.20 최초
 *
*/
#pragma once
#include "_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 (Global variable) */
/* ------------------------------------------------------------------------ 노출 함수 선언 (Global Function) */
extern void Manage_CheckRunning(void);
extern void Manage_Check(uint32_t _unit250ms);

#if PRINT_MANAGER
	#define MANAGE_INTO(ms250)     Manage_Check(ms250)
	#define MANAGE_INTO_RUN()      Manage_CheckRunning()
#else
	#define MANAGE_INTO(ms250)
	#define MANAGE_INTO_RUN()
#endif
