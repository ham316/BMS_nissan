/**
 * @file       my_common.h
 * @brief      공통 전역 함수들
 * @author     HDC
 * @note      
 * @date       2021.07.15
 * @change     2021.07.15 최초 생성
*/
#pragma once
#include "my_type.h"

#define ENABLE_LAST_ERROR  (1) /* 활성화시 전역 마지막 에러 및 버퍼 사용 */
#define ENABLE_MNG_WAIT    (1) /* 활성화시 매니저 모드 wait (os 사용시) */
#define ENABLE_MAIN_WAIT   (1) /* 활성화시 Main Task 진입시 까지 wait (os 사용시) */

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
#if ENABLE_LAST_ERROR
	#define MAX_GA_BUFFER 32
	extern char ga_Buffer[MAX_GA_BUFFER];  /* 프로그램 버퍼(예비) */
	extern int16_t ga_LastError;           /* 마지막 에러 표시 */
#endif

#if ENABLE_MNG_WAIT
	extern int8_t  ga_MngStart;
	#define MNG_SET()         ga_MngStart = 1
	#define MNG_CLEAR()       ga_MngStart = 0
	#define MNG_WAIT()        while(ga_MngStart) { Wait_ms(330); }
#else
	#define MNG_SET()
	#define MNG_CLEAR()
	#define MNG_WAIT()
#endif

#if ENABLE_MAIN_WAIT
	extern int8_t   ga_MainStart;
	#define START_SET()       ga_MainStart = 1; Wait_ms(10);
	#define START_WAIT()      while(!ga_MainStart) { Wait_ms(330); }
#else
	#define START_SET()
	#define START_WAIT()
#endif
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
