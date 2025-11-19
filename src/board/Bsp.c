#include "Bsp.h"
#include "Power_Ip.h"

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool Bsp_Init(void)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		singletone = true;
	}
	return true;
}

extern void Bsp_McuReset(void)
{
	//Functional Reset
	Power_Ip_PerformReset((const Power_Ip_HwIPsConfigType *)&Power_Ip_HwIPsConfigPB);
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Bsp(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
		case 'M':
		case ' ': {
			mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
			mprint("%s", "#     > 1: Reset      2:                                    \r\n");
			mprint("%s", "# \r\n");
			mprint("%s", "# loop> A: delay check 1s [exit:'x']                             \r\n");
			mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
		} break;

		//#####
		case '1': Bsp_McuReset(); break;

		//#####
        case 'A':
			{
				uint32 tick_base;
				uint32 tick_curr;
            	while (!DUart_IsRxChar('x'))
				{
					tick_base = Systick_Get();
					Delay_us(1000 * 1000);
					tick_curr = Systick_Get();
					mprint("\t 1s tick: %lu ms \r\n", (tick_curr - tick_base));
				}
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
