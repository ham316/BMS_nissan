#include "_global.h"
#include <stdio.h>
#include <string.h>
/* ------------------------------------------------------------------------ 전역 변수 및 정의 (Global variable) */
GLOBALt  ga_Global;

DATA_INFOt   ga_Data;         /* 전역으로 관리하는 1회 측정 데이터 관련 */
CONFIG_INFOt ga_Config;       /* 전역으로 관리하는 설정 데이터 */

PK_BUFFERt   ga_pkStore;
/* ------------------------------------------------------------------------ 내부 변수 및 정의 (Local global variable) */
/* ------------------------------------------------------------------------ 내부 함수 선언 (Local Function Prototype) */
/* ------------------------------------------------------------------------ HW 내부함수 재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern void Global_Init(void)
{
	MNG_CLEAR();
	memset(&ga_Global, 0x00, sizeof(ga_Global));
	ga_Global.board_type  = E_BOARD_BMS_TEST;

	ga_Global.device_id = 0x00;  /* 최초 초기화(NONE 로) */
	memset(&ga_pkStore, 0x00, sizeof(ga_pkStore));
}
extern void Global_UseSettingRefresh(void)
{
	PK_SETTINGt* pset = &ga_pkStore.flashset.Setting;

	ga_Global.Qstd              = pset->PackCapacity * 0.01f;
	//ga_Global.CT_max            = pset->CTSensor_max * 0.1;
	//ga_Global.CT_scale          = pset->CTSensor_scale * 0.01;
	//ga_Global.CT_idleTH         = pset->CTSensorIdleTH * 0.1;
}

/* ############################################################# system tick */
static volatile uint32 g_sysTick = 0;
static volatile uint32 g_sysTickFlag = 0;
static volatile uint32 g_sec_sysTick = 0;

volatile bool Task10msFlag = false;
volatile bool Task50msFlag = false;
volatile bool Task100msFlag = false;
volatile bool Task1000msFlag = false;

volatile bool Task10msOffsetFlag = false;
volatile bool Task50msOffsetFlag = false;
volatile bool Task100msOffsetFlag = false;

void SysTick_Handler(void) {
	++g_sysTick;
	++g_sysTickFlag;

	if (g_sysTickFlag % 10 == 0) {
		Task10msFlag = true;
		if (g_sysTickFlag % 50 == 0) {
			Task50msFlag = true;
			if (g_sysTickFlag % 100 == 0) {
				Task100msFlag = true;
				if (g_sysTickFlag % 1000 == 0) {
					Task1000msFlag = true;
					g_sysTickFlag = 0;
				}
			}
		}
	}

    /* 5msec shift 10msec timing */
	if ((g_sysTickFlag + 5) % 10 == 0) {
		Task10msOffsetFlag = true;
		if ((g_sysTickFlag + 5) % 50 == 0) {
			Task50msOffsetFlag = true;
			if ((g_sysTickFlag + 5) % 100 == 0) {
				Task100msOffsetFlag = true;
			}
		}
	}
}

extern void Systick_Init(void) {
	S32_SysTick->RVR  = S32_SysTick_RVR_RELOAD(160000000U / 1000U);   /* 1ms setting */
	S32_SysTick->CVR  = S32_SysTick_CVR_CURRENT(0U);
	S32_SysTick->CSRr = S32_SysTick_CSR_ENABLE(1u) | S32_SysTick_CSR_TICKINT(1u) | S32_SysTick_CSR_CLKSOURCE(1u);
}
extern void Systick_DeInit(void) {
	S32_SysTick->RVR  = S32_SysTick_RVR_RELOAD(160000000U / 1000U);   /* 1ms setting */
	S32_SysTick->CVR  = S32_SysTick_CVR_CURRENT(0U);
	S32_SysTick->CSRr = S32_SysTick_CSR_ENABLE(0u) | S32_SysTick_CSR_TICKINT(0u) | S32_SysTick_CSR_CLKSOURCE(0u);
}
extern uint32 Systick_Get(void) {
	return g_sysTick;
}
extern void Systick_Delay(uint32 _delay) {
	uint32 tickstart = Systick_Get();
	uint32 wait      = _delay;

	if (wait < 0xFFFFFFFFU) {
		wait += 1;
	}

	while ((Systick_Get() - tickstart) < wait) {
	}
}







/* swkim, this is for the stop watch function */
/*  Variables related to the timer */
static uint32_t start_time;
static uint32_t end_time;

static uint32_t start_time_soh;
static uint32_t end_time_soh;


/*  Function to start the timer */
extern void Sys_sec_start_timer(void) {
    start_time = g_sec_sysTick; /*  Save TPM1 counter value */
}

/*  Function to pause the timer */
extern void Sys_sec_pause_timer(void) {
    start_time = 0; /*  Save TPM1 counter value */
}

/*  Function to stop the timer and return elapsed time */
extern uint32_t Sys_sec_stop_timer(void) {
    end_time = g_sec_sysTick; /*  Save counter value */
    if (end_time >= start_time) {
        return end_time - start_time;
    } else {
        return (0xFFFFFFFF - start_time) + end_time;
    }
}

/* ------------------------------------------------------------------------ ?붾쾭源?諛??뚯뒪???⑥닔??*/

/* ##### */
extern void Global_Assert(bool _condition)
{
	if( !_condition )
	{
		TRACEerr("%s", "status error");
	}
    while (!_condition)
    {
        /* Loop forever */
    }
}

