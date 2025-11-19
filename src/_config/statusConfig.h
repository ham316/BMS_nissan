/**
 * @file       statusConfig.h
 * @brief      상태 정보
 * @author     HDC
 * @note      
 * @date       2024.04.15
 * @change
*/
#pragma once
#include "../_common/_include.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define ENABLE_STATUS_PRINT    (1)  /* 상태 문자열 출력 */
#define ENABLE_STATUS_TIME     (0)  /* 상태 시간 출력 */

typedef enum /* 프로그램의 현재 상태 */
{
    E_STATUS_NONE = 0,

    E_STATUS_BOOTING,        /* 최초 시작시 해주어야 할것들 */
    E_STATUS_INIT_JOIN,      /* 최초 JOIN        - 최초 LoRaWAN JOIN */
    E_STATUS_INIT_TIMESYNC,  /* 최초 시각동기       - 사용시는 안되면 될때 까지 해야한다(주기적으로) */

    E_STATUS_MEASURE,        /* 측정 타이밍        - 보통 측정과 전송 같이 해버림 */
    E_STATUS_SEND,           /* 주기 전송 타이밍     - 측정과 전송을 분리할 경우 사용(보통 측정에서 같이 해버림) */
    E_STATUS_TIMESYNC,       /* 주기 시각동기 타이밍  - 시각동기 사용시 사용(보통 측정에서 같이 해버림 - 00시) */
    E_STATUS_EVENT,          /* 이벤트 발생 */

	/* ########################################### */

    E_STATUS_SLEEP_START,
    E_STATUS_SLEEP,
    E_STATUS_WAKEUP,
    E_STATUS_DEEP2WAKEUP,    /* deepsleep 에서 깨어난 경우 처리 할 것들 */
    E_STATUS_DEEPSLEEP,      /* deepsleep 에서 들어가는 경우 처리 할 것들 */
    E_STATUS_SETUP,          /* 셋업 할것 트리거 */

    E_STATUS_COUNT           /* 상태 갯수 */
}E_STATUS;

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern void Status_Change(uint8_t _status);
extern E_STATUS Status_Get(void);
extern bool Status_IsChange(void);
extern void Status_In(uint8_t _status);

extern bool Status_IsNot(uint8_t _status);
extern bool Status_Is(uint8_t _status);
extern bool Status_IsRange(uint8_t _s, uint8_t _e);

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
