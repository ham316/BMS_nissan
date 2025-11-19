/**
 * @file       my_time.h
 * @brief      my_time 관련
 * @author     HDC
 * @note       2035년 말이 넘으면 64bit 기준으로 해야한다. 일단 32bit로 (8byte의 부담)
 * @date       2018.06.21
 * @change     2018.06.21 최초 생성
 *             2021.07.28 STM32 대응 수정
*/
#pragma once
#include "../my_type.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define TIME_ADD_GMT9_SECOND     (32400L)

#pragma pack(push, 1)
typedef struct _DATE_TIME {
    uint16_t year;  /* [0 ~] */
    uint8_t month;  /* [1,12] */
    uint8_t day;    /* [1,31] */
    uint8_t hour;   /* [0,23] */
    uint8_t min;    /* [0,59] */
    uint8_t sec;    /* [0,59] */
} DATE_TIME;
#pragma pack(pop)

typedef struct _DATE_TIME_INFO {
    uint32_t total_second;  /* 1970 년부터 시작이라고 보면됨 */
    uint32_t sync_second;   /* 시각동기 후 경과된 시간 */
    bool sync_flag;         /* 1이면 시각동기 된적이 있다.(시간 구동중의미) */
} DATE_TIME_INFO;


/* ------------------------------------------------------------------------ 노출 변수 (Global variable) */
extern DATE_TIME_INFO ga_TimeInfo;  /* 초단위 증가로 time.h 를 이용하여 변환할 경우 사용 */
extern DATE_TIME ga_TimeCalc;       /* Time_Calc()를 이용하여 시간값을 1초마다 계산하여 유지 할 경우 사용 */

/* ------------------------------------------------------------------------ 노출 함수 선언 (Global Function) */
extern void Time_Init(void);  /* 다시 초기화가 필요할대 사용 */

extern void Time_Set(DATE_TIME* _dt, int32_t _sec_calc);    /* 시간설정 - _sec_calc = 보정 second */
extern void Time_SetSec(uint32_t _sec, int32_t _sec_calc);  /* 초값으로 바로 설정, 시간설정 - _sec_calc = 보정 second */
extern DATE_TIME* Time_Get(void);                               /* 시간 가져오기 */
extern DATE_TIME* Time_GetLocal(void);                          /* GMT+9 한국시간 */
extern DATE_TIME Time_GetValue(void);                           /* 시간 value 타입으로 넘겨주기 */
extern DATE_TIME Time_GetValueLocal(void);                      /* GMT+9 시간 value 타입으로 넘겨주기 */
extern struct tm* Time_Second2TmPtr(uint32_t _sec);         /* time.h 구조체 직접 리턴 */
extern DATE_TIME* Time_Second2DateTime(uint32_t _sec);      /* 초값을 시간값으로 변환 */
extern DATE_TIME* Time_Second2DateTimeLocal(uint32_t _sec); /* GMT+9 초값을 시간값으로 변환 */
extern void Time_Second2DateTimeRef(uint32_t _sec, DATE_TIME* _dst);
extern uint32_t Time_DateTime2Second(DATE_TIME* _pdt);  /* 시간을 초값으로 변환 */

extern char* Time_GetString(DATE_TIME* _pdt);        /* yyyyMMddHHmmss */
extern char* Time_GetStringFormat(DATE_TIME* _pdt);  /* yyyy-MM-dd HH:mm:ss */

extern void Time_Calc(DATE_TIME* _dt);

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_DEBUG
#endif
