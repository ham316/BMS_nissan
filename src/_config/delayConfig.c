#include "delayConfig.h"
#include "_appConfig.h"

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
#if ENABLE_OS
	#include "cmsis_os.h"
	#define DELAY_OS(ms)      osDelay(ms)
#else
	#define DELAY_OS(ms)      0
#endif
static  uint8_t ga_isOsDelayStart = OFF;
#define DELAY_DRIVER(ms)      Delay_us(ms * 1000)

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
static void __delay(uint32_t _delay)
{
	static volatile uint32_t time_delay = 0;
	while (time_delay < _delay) {
		time_delay++;
	}
	time_delay = 0;
}

/* #### 코드 loop delay */
extern void Delay_us(uint32_t _us)
{
	__delay(16 * _us);;
}

/* #### Driver delay */
extern void Delay_ms(uint32_t _ms)
{
	DELAY_DRIVER(_ms);
}
extern void Delay_sec(uint32_t _sec)
{
    uint32_t ii;
    uint32_t max = _sec * 10;
    for (ii = 0; ii < max; ++ii) {
    	DELAY_DRIVER(100);
    }
}


/* #### OS delay */
extern void Wait_ms(uint32_t _ms)
{
	if( ga_isOsDelayStart == OFF || !DELAY_OS(_ms) )
		DELAY_DRIVER(_ms);
}
extern void Wait_sec(uint32_t _sec)
{
    uint32_t ii;
    uint32_t max = _sec * 10;
    for (ii = 0; ii < max; ++ii) {
    	if( !DELAY_OS(100) )
    		DELAY_DRIVER(100);
    }
}
extern void Wait_DelayEnable(void)
{
	ga_isOsDelayStart = ON;
}

extern void YIELD(void)
{
#if ENABLE_OS
	taskYIELD();
#endif
}
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */

