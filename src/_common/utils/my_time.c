#include "my_time.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#define START_YEAR 1900    /* ## STM32 */
/* #define START_YEAR 1970  //## MSP */

/* ------------------------------------------------------------------------ 전역 변수 및 정의 (Global variable) */
DATE_TIME_INFO ga_TimeInfo = {0L, 0L, false};  /* 1970년 1월 1일 */
DATE_TIME ga_TimeCalc = {0, 1, 1, 0, 0, 0};

/* ------------------------------------------------------------------------ 내부 변수 및 정의 (Local global variable) */
/* ------------------------------------------------------------------------ 내부 함수 선언 (Local Function Prototype) */
/* ------------------------------------------------------------------------ HW 내부함수 재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern void Time_Init(void) {
	/* ## MSP */
    /* _tz.timezone = -10800L;  //때려맞춤, -3 * 3600 기본 6으로 되어 있는듯  //cf> 한국 (9 * 3600) = 32400L 더해줌 */
	/* ## STM32 */
	/* setenv("TZ", "UTC", 1); */

    ga_TimeInfo.total_second = 0L;
    ga_TimeInfo.sync_second = 0L;
    ga_TimeInfo.sync_flag = false;

    ga_TimeCalc.year = 0;
    ga_TimeCalc.month = 1;
    ga_TimeCalc.day = 1;
    ga_TimeCalc.hour = 0;
    ga_TimeCalc.min = 0;
    ga_TimeCalc.sec = 0;
}

extern void Time_Set(DATE_TIME* _dt, int32_t _sec_calc) {
    struct tm tm_v;

    tm_v.tm_year  = _dt->year - START_YEAR;
    tm_v.tm_mon   = _dt->month - 1;
    tm_v.tm_mday  = _dt->day;
    tm_v.tm_hour  = _dt->hour;
    tm_v.tm_min   = _dt->min;
    tm_v.tm_sec   = _dt->sec;
    tm_v.tm_isdst = 0;

    ga_TimeInfo.total_second = (uint32_t)mktime(&tm_v);
    ga_TimeInfo.total_second += _sec_calc;
    ga_TimeInfo.sync_second = 0L;
}

extern void Time_SetSec(uint32_t _sec, int32_t _sec_calc) {
    ga_TimeInfo.total_second = _sec;
    ga_TimeInfo.total_second += _sec_calc;
    ga_TimeInfo.sync_second = 0L;
}

extern DATE_TIME* Time_Get(void) {
    static DATE_TIME time;
    struct tm* tm_ptr;
    time_t time_curr = (time_t)ga_TimeInfo.total_second;

    tm_ptr = localtime(&time_curr);
    time.year  = tm_ptr->tm_year + START_YEAR;
    time.month = tm_ptr->tm_mon + 1;
    time.day   = tm_ptr->tm_mday;
    time.hour  = tm_ptr->tm_hour;
    time.min   = tm_ptr->tm_min;
    time.sec   = tm_ptr->tm_sec;

    return &time;
}
extern DATE_TIME* Time_GetLocal(void) {
    static DATE_TIME time;
    struct tm* tm_ptr;
    time_t time_curr = (time_t)(ga_TimeInfo.total_second + TIME_ADD_GMT9_SECOND);

    tm_ptr = localtime(&time_curr);
    time.year  = tm_ptr->tm_year + START_YEAR;
    time.month = tm_ptr->tm_mon + 1;
    time.day   = tm_ptr->tm_mday;
    time.hour  = tm_ptr->tm_hour;
    time.min   = tm_ptr->tm_min;
    time.sec   = tm_ptr->tm_sec;

    return &time;
}

extern DATE_TIME Time_GetValue(void) {
    DATE_TIME time;
    struct tm* tm_ptr;
    time_t time_curr = (time_t)ga_TimeInfo.total_second;

    tm_ptr = localtime(&time_curr);

    time.year = tm_ptr->tm_year + START_YEAR;
    time.month = tm_ptr->tm_mon + 1;
    time.day = tm_ptr->tm_mday;
    time.hour = tm_ptr->tm_hour;
    time.min = tm_ptr->tm_min;
    time.sec = tm_ptr->tm_sec;

    return time;
}
extern DATE_TIME Time_GetValueLocal(void) {
    DATE_TIME time;
    struct tm* tm_ptr;
    time_t time_curr = (time_t)(ga_TimeInfo.total_second + TIME_ADD_GMT9_SECOND);

    tm_ptr = localtime(&time_curr);

    time.year = tm_ptr->tm_year + START_YEAR;
    time.month = tm_ptr->tm_mon + 1;
    time.day = tm_ptr->tm_mday;
    time.hour = tm_ptr->tm_hour;
    time.min = tm_ptr->tm_min;
    time.sec = tm_ptr->tm_sec;

    return time;
}

extern struct tm* Time_Second2TmPtr(uint32_t _sec) {
	time_t sec = (time_t)_sec;
    return localtime(&sec);
}

extern DATE_TIME* Time_Second2DateTime(uint32_t _sec) {
    static DATE_TIME time;
    struct tm* tm_ptr;
    time_t sec = (time_t)_sec;

    tm_ptr = localtime(&sec);

    time.year = tm_ptr->tm_year + START_YEAR;
    time.month = tm_ptr->tm_mon + 1;
    time.day = tm_ptr->tm_mday;
    time.hour = tm_ptr->tm_hour;
    time.min = tm_ptr->tm_min;
    time.sec = tm_ptr->tm_sec;

    return &time;
}
extern DATE_TIME* Time_Second2DateTimeLocal(uint32_t _sec) {
    static DATE_TIME time;
    struct tm* tm_ptr;
    time_t sec = (time_t)(_sec + TIME_ADD_GMT9_SECOND);

    tm_ptr = localtime(&sec);

    time.year = tm_ptr->tm_year + START_YEAR;
    time.month = tm_ptr->tm_mon + 1;
    time.day = tm_ptr->tm_mday;
    time.hour = tm_ptr->tm_hour;
    time.min = tm_ptr->tm_min;
    time.sec = tm_ptr->tm_sec;

    return &time;
}

extern void Time_Second2DateTimeRef(uint32_t _sec, DATE_TIME* _dst) {
    struct tm* tm_ptr;
    time_t sec = (time_t)_sec;
    tm_ptr = localtime(&sec);

    _dst->year = tm_ptr->tm_year + START_YEAR;
    _dst->month = tm_ptr->tm_mon + 1;
    _dst->day = tm_ptr->tm_mday;
    _dst->hour = tm_ptr->tm_hour;
    _dst->min = tm_ptr->tm_min;
    _dst->sec = tm_ptr->tm_sec;
}

extern uint32_t Time_DateTime2Second(DATE_TIME* _pdt) {
    struct tm tm_val;

    if (_pdt->year < 1970)
        return 0;

    tm_val.tm_year = _pdt->year - START_YEAR;
    tm_val.tm_mon = _pdt->month - 1;
    tm_val.tm_mday = _pdt->day;
    tm_val.tm_hour = _pdt->hour;
    tm_val.tm_min = _pdt->min;
    tm_val.tm_sec = _pdt->sec;
    tm_val.tm_isdst = 0;

    return mktime(&tm_val);
}

extern char* Time_GetString(DATE_TIME* _pdt) {
    static char buffer[15];
    sprintf(buffer, "%04d%02d%02d%02d%02d%02d", _pdt->year, _pdt->month, _pdt->day, _pdt->hour, _pdt->min, _pdt->sec);
    return buffer;
}
extern char* Time_GetStringFormat(DATE_TIME* _pdt) {
    static char buffer[20];
    sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d", _pdt->year, _pdt->month, _pdt->day, _pdt->hour, _pdt->min, _pdt->sec);
    return buffer;
}

/*  자체 계산할 때 사용 */
extern void Time_Calc(DATE_TIME* _dt) {
    /* 윤년 계산    => year % 4 == 0 윤년인데 이중에서 % 100 == 0은 윤년아님 */
    /* 2월이 29일임 => year % 400 == 0 무조건 윤년 */
    /*                                1월 2월 ....                                12월 */
    static const uint8_t days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (_dt->sec >= 60) {
        _dt->sec = 0;
        _dt->min++;
    }
    if (_dt->min >= 60) {
        _dt->min = 0;
        _dt->hour++;
    }
    if (_dt->hour >= 24) {
        _dt->hour = 0;
        _dt->day++;
    }

    if (_dt->month == 2  /* 2월이면 윤년 검사 */
        && ((_dt->year % 4 == 0 && _dt->year % 100 != 0) || (_dt->year % 400 == 0))) {
        /* 윤년 */
        if (_dt->day > 29)  /* 29 = days[_dt->month] + 1 */
        {
            _dt->day = 1;
            _dt->month++;
        }
    } else {
        /* 일반 */
        if (_dt->day > days[_dt->month]) {
            _dt->day = 1;
            _dt->month++;
        }
    }

    if (_dt->month > 12) {
        _dt->month = 1;
        _dt->year++;
    }
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_DEBUG
#endif
