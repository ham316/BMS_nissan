/**
 * @file       printConfig.h
 * @brief      print 관련 설정
 * @author     HDC
 * @note
 * @date       2024.04.15
 * @change
*/
#pragma once
#include <stdio.h>
#include "../_common/_include.h"

#define ENABLE_USER_PRINTF     (0)  /* _write 재정의 대신 대신 유저 설정 DEBUG_Print 함수 사용 */
#if ENABLE_USER_PRINTF
	extern void DEBUG_Print(char* _fmt, ... );
	#define printf           DEBUG_Print
	#define fflush(stdout)
#endif

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define PRINT_DEBUG            (0)  /* 디버깅 메뉴 출력 시 활성화 */
#define PRINT_MANAGER          (1)  /* 관리모드 진입 사용 시 활성화(매니져 모드 이걸로 이루어져 있음) */
#define PRINT_MESSAGE          (1)  /* 로그 프린트 메시지 사용 시 활성화 */
#define PRINT_TRACE            (0)  /* 개발 디버깅 출력 시 활성화 */
#define PRINT_TRACE_STL        (0)  /* 셀프 테스트 프린트 사용 시 활성화 */

/* cf> 프린트 쓸경우 여러 문장 매크로 이므로, 사용시 {} 생략 주의 할것 */
#if PRINT_MANAGER
	#define mprint(fmt, ...)        \
		printf(fmt, ##__VA_ARGS__); \
		fflush(stdout)
#else
	#define mprint(fmt, ...)
#endif

#if PRINT_MESSAGE
	#define printlog(fmt, ...)      \
		printf(fmt, ##__VA_ARGS__); \
		fflush(stdout)
	#define printlogln(fmt, ...)      \
		printf(fmt "\r\n", ##__VA_ARGS__); \
		fflush(stdout)
#else
	#define printlog(fmt, ...)
	#define printlogln(fmt, ...)
#endif

#if PRINT_DEBUG
	#define dprint(fmt, ...)                                           \
		printf("DEBUG> %-20s > " fmt "\r\n", __func__, ##__VA_ARGS__); \
		fflush(stdout)
#else
	#define dprint(fmt, ...)
#endif



/* #define CODE_FILE_NAME  (strrchr(__FILE__,'\\')+1) */
#define CODE_FILE_NAME  __FILE__
#if PRINT_TRACE
	#define TRACE(fmt, ...)                                                                                 \
		printf("\t\tTRACE[NOR]%4d:%-20s> %-15s> " fmt "\r\n", (int)__LINE__, CODE_FILE_NAME, __func__, ##__VA_ARGS__); \
		fflush(stdout)
	#define TRACEerr(fmt, ...)                                                                              \
		printf("\t\tTRACE[ERR]%4d:%-20s> %-15s> " fmt "\r\n", (int)__LINE__, CODE_FILE_NAME, __func__, ##__VA_ARGS__); \
		fflush(stdout)
	/* 결과 자세히 찍기 */
	#define TRACErlt(fmt, ...)                                                                              \
		printf("\t\tTRACE[RLT]%4d:%-20s> %-15s> " fmt "\r\n", (int)__LINE__, CODE_FILE_NAME, __func__, ##__VA_ARGS__); \
		fflush(stdout)
	/* 알고리즘 과정 자세히 찍기 */
	#define TRACEago(fmt, ...)                                                       \
		if( ga_Global.print_algorithm ) {                                            \
		printf("\t%4d: %-15s> " fmt "\r\n", (int)__LINE__, __func__, ##__VA_ARGS__); \
		fflush(stdout); }
		/* printf("\t\tTRACE[AGO]%4d:%-20s> %-15s> " fmt "\r\n", (int)__LINE__, CODE_FILE_NAME, __func__, ##__VA_ARGS__); */
		/* fflush(stdout) */
#else
	#define TRACE(fmt, ...)
	/* #define TRACEerr(fmt, ...)  //trace 죽여도 err은 찍게 살려둠 */
	#define TRACEerr(fmt, ...)                                                                              \
		printf("\t\tTRACE[ERR]%4d:%-20s> %-15s> " fmt "\r\n", (int)__LINE__, CODE_FILE_NAME, __func__, ##__VA_ARGS__); \
		fflush(stdout)
	#define TRACErlt(fmt, ...)
	#define TRACEago(fmt, ...)
#endif

#if PRINT_TRACE_STL
	#define TRACEstl(fmt, ...)                                  \
		printf("%-25s > " fmt "\r\n", __func__, ##__VA_ARGS__); \
		fflush(stdout)
#else
	#define TRACEstl(fmt, ...)
#endif


/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
/* ##### 디버깅 print 관련 (매니져 모드 등) */
extern void DUart_Clear(void);
extern int DUart_GetChar(void);
extern int DUart_GetCharUpper(void);
extern bool DUart_IsRxChar(char _ch);
extern int DUart_WaitCharBlocking(void);
extern bool DUart_WaitGetString(char* _dst, uint16_t _length);

/* ##### print 출력 관련 */
extern void Print_StringHex(uint8_t* _pdata, int _length, char* _label);
extern void Print_StringHex16ea(uint8_t *_pdata, int _length, char* _label);
extern void Print_StringChar(uint8_t* _pdata, int _length, char* _label);

