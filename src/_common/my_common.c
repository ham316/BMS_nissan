#include "my_common.h"

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
#if ENABLE_LAST_ERROR
	char ga_Buffer[MAX_GA_BUFFER];
	int16_t ga_LastError;
#endif

#if ENABLE_MNG_WAIT
	int8_t  ga_MngStart = 0;
#endif

#if ENABLE_MAIN_WAIT
	int8_t  ga_MainStart = 0;
#endif
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
