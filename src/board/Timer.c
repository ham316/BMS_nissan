#include "Timer.h"
#include "Pit_Ip.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
#include "Led.h"
void Timer_Callback(void)
{
	Led_Toggle(E_LED_BLUE);
}

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool Timer_Init(void)
{
	static uint8_t singletone = false;
	if( !singletone )
	{
		singletone = true;
	}


	/* Initialize channel 0 */
	Pit_Ip_InitChannel(TIMER_PIT_INST0, PIT_0_CH_0);
	/* Enable channel interrupt PIT_0 - CH_0 */
	Pit_Ip_EnableChannelInterrupt(TIMER_PIT_INST0, TIMER_PIT_INST0_CH0);

	return true;
}


/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Timer(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
		case 'M':
		case ' ': {
			mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
			mprint("%s", "# start> 1:40000000hz(1s)  2:20000000hz(0.5s)  3:  4: \r\n");
			mprint("%s", "# stop > 5:Stop            6:                  7:  8: \r\n");
			mprint("%s", "\r\n");
			mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
		} break;

		//#####
		case '1':
			{
				StatusType status;
				status = (StatusType)Pit_Ip_StartChannel(TIMER_PIT_INST0, TIMER_PIT_INST0_CH0, 40000000);
				if( status == E_OK ) {
					mprint("%s", "\t 1s OK \r\n");
				} else {
					mprint("%s", "\t 1s ERROR \r\n");
				}
			}
			break;

		case '2':
			{
				StatusType status;
				status = (StatusType)Pit_Ip_StartChannel(TIMER_PIT_INST0, TIMER_PIT_INST0_CH0, 20000000);
				if( status == E_OK ) {
					mprint("%s", "\t 0.5s OK \r\n");
				} else {
					mprint("%s", "\t 0.5s ERROR \r\n");
				}
			}
			break;

		case '5':
			{
				Pit_Ip_StopChannel(TIMER_PIT_INST0, TIMER_PIT_INST0_CH0);
				mprint("%s", "\t Stop \r\n");
			}
			break;

            //###########################
            case 'X': return 'M';  //Exit
        } // switch(toupper(key))

        mprint("%s", "Select> ");
        key = DUart_WaitCharBlocking();
        mprint("%c \r\n", key);
    } // while( true )
}
//############################################################# end Manage
#endif
