#include "statusConfig.h"
#include "_appConfig.h"
#include "printConfig.h"

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
static volatile E_STATUS ga_Status  = E_STATUS_NONE;
static volatile bool     g_IsChange = false;

#if ENABLE_STATUS_PRINT
char*    ga_StatusARS[E_STATUS_COUNT] =
{
    "NONE"

    , "BOOTING"
    , "INIT_JOIN"
    , "INIT_TIMESYNC"

    , "MEASURE"
    , "SEND"
    , "TIMESYNC"
    , "EVENT"

    , "SLEEP_START"
    , "SLEEP"
    , "WAKEUP"
    , "DEEP2WAKEUP"
    , "DEEPSLEEP"

    , "SETUP"
};
#endif

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
/* ##### 상태 처리 */
extern void Status_Change(uint8_t _status)
{
#if	ENABLE_STATUS_PRINT
	printlog("[STATUS STEP] %s -> %s \r\n", ga_StatusARS[ga_Status], ga_StatusARS[_status]);
#endif
	if( ga_Status != _status)
		g_IsChange = true;
    ga_Status = (E_STATUS)_status;
}

extern E_STATUS Status_Get(void)
{
	return ga_Status;
}

extern bool Status_IsChange(void)
{
	if( g_IsChange ) {
		g_IsChange = false;
		return true;
	}
	return false;
}

extern void Status_In(uint8_t _status)
{
#if	ENABLE_STATUS_PRINT
#if ENABLE_STATUS_TIME
	printlog("[STATUS STEP] [%s] in %s \r\n", Time_GetStringFormat(Time_GetLocal()), ga_StatusARS[_status]);
#else
	printlog("[STATUS STEP] in %s \r\n", ga_StatusARS[_status]);
#endif
#endif
}

extern bool Status_IsNot(uint8_t _status)
{
	return (ga_Status != _status) ? true : false;
}
extern bool Status_Is(uint8_t _status)
{
	return (ga_Status == _status) ? true : false;
}
extern bool Status_IsRange(uint8_t _s, uint8_t _e)
{
	return ((ga_Status >= _s) && (ga_Status <= _e)) ? true : false;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */

