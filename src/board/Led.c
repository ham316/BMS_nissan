#include "Led.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern void Led_Init(void)
{
}
extern void Led_Sleep(void)
{
}

#define TOGGLE_PIN_LED(PORT, PIN)  Siul2_Dio_Ip_WritePin(PORT, PIN, Siul2_Dio_Ip_ReadPin(PORT, PIN) == 1 ? STD_LOW : STD_HIGH)
extern void Led_Toggle(E_LED _kind)
{
    switch(_kind)
    {
    case E_LED_GREEN: TOGGLE_PIN_LED(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN); break;
    case E_LED_BLUE:  TOGGLE_PIN_LED(RGBLED0_BLUE_PORT,  RGBLED0_BLUE_PIN);  break;
    case E_LED_ALL:
    	TOGGLE_PIN_LED(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN);
    	TOGGLE_PIN_LED(RGBLED0_BLUE_PORT,  RGBLED0_BLUE_PIN);
    	break;
    }
}
extern void Led_OnOff(E_LED _kind, bool _ison)
{
    if(_ison)
    {
        switch(_kind)
        {
		case E_LED_GREEN: Siul2_Dio_Ip_WritePin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN, STD_HIGH); break;
		case E_LED_BLUE:  Siul2_Dio_Ip_WritePin(RGBLED0_BLUE_PORT,  RGBLED0_BLUE_PIN,  STD_HIGH); break;
		case E_LED_ALL:
			Siul2_Dio_Ip_WritePin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN, STD_HIGH);
			Siul2_Dio_Ip_WritePin(RGBLED0_BLUE_PORT,  RGBLED0_BLUE_PIN,  STD_HIGH);
			break;
        }
    }
    else
    {
        switch(_kind)
        {
		case E_LED_GREEN: Siul2_Dio_Ip_WritePin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN, STD_LOW); break;
		case E_LED_BLUE:  Siul2_Dio_Ip_WritePin(RGBLED0_BLUE_PORT,  RGBLED0_BLUE_PIN,  STD_LOW); break;
		case E_LED_ALL:
			Siul2_Dio_Ip_WritePin(RGBLED0_GREEN_PORT, RGBLED0_GREEN_PIN, STD_LOW);
			Siul2_Dio_Ip_WritePin(RGBLED0_BLUE_PORT,  RGBLED0_BLUE_PIN,  STD_LOW);
			break;
        }
    }
}
extern void Led_Blank(E_LED _kind, uint16_t _interval, int16_t _count)
{
    int16_t ii;

    for(ii=0; ii<_count * 2; ++ii)   //_count * 2 = 깜빡이 하나로 해서 카운팅 되야 하므로
    {
    	Led_Toggle(_kind);
        Delay_ms(_interval);
    }
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Led(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "# All On/Off> A:off          B:on                          \r\n");
                mprint("%s", "# All Blank > C:(SHORT,3)    D:(LONG, 2)                   \r\n");
                mprint("%s", "# \r\n");
                mprint("%s", "# Toogle    > 1:             2:GREEN         3:BLUE        \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
            } break;

            //#####
            case 'A': Led_OnOff(E_LED_ALL, OFF); break;
            case 'B': Led_OnOff(E_LED_ALL, ON);  break;

            case 'C': Led_Blank(E_LED_ALL, LED_SHORT, 3); break;
            case 'D': Led_Blank(E_LED_ALL, LED_LONG, 2);  break;

            case '1': break;
            case '2': Led_Toggle(E_LED_GREEN ); break;
            case '3': Led_Toggle(E_LED_BLUE  ); break;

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
