#include "_manager.h"
#include <time.h>
#include "board/_include.h"
#include "sensor/_include.h"
#include "app/_include.h"

/* ------------------------------------------------------------------------ 전역 변수 및 정의 (Global variable) */
/* ------------------------------------------------------------------------ 내부 변수 및 정의 (Local global variable) */
/* ------------------------------------------------------------------------ 내부 함수 선언 (Local Function Prototype) */
static void Manage_Menu(void);
#if PRINT_MANAGER
	static void Manage_TypeSizeCheck(void);  /* 프로그램 환경 정보 */
	static void Manage_DeviceInfo(void);     /* 내부 정보 */
#endif
/* ------------------------------------------------------------------------ HW 내부함수 재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern void Manage_CheckRunning(void)
{
	if ( toupper(DUart_GetChar()) == 'X')
		Manage_Check(5);
}

extern void Manage_Check(uint32_t _unit250ms)
{
	uint32_t count = 0;
	char key;
	MNG_SET();

	mprint("%s", "Press the space bar, if you want to ManageMent Mode.\r\n");
	DUart_Clear();
	while (count < _unit250ms)
	{
		key = DUart_GetChar();
		if (key == ' ') {
			Manage_Menu();
			mprint("%s", "Manage End.\r\n");
			MNG_CLEAR();
			return;
		}

		count++;
		mprint("%s", ".");
		Delay_ms(249);
	}
	mprint("%s", "\r\n");
	MNG_CLEAR();
}


static void Manage_Menu(void) {
#ifdef PRINT_MANAGER
	char key = 'M';
#define MENU()   \
		mprint("%s", "\r\n################ [ Manager Mode] ################           \r\n");  \
		mprint("%s", "####################  Menu  #####################               \r\n");  \
		mprint("%s", "# A: Bsp               B: Uart             C: Led               \r\n");  \
		mprint("%s", "# D: ADC               E: CAN              F: Gpio              \r\n");  \
		mprint("%s", "# G: SPI               H: Flash            I: Timer             \r\n");  \
		mprint("%s", "# J:                   K:                  L:                   \r\n");  \
		mprint("%s", "# N:                   O:                  P:                   \r\n");  \
		mprint("%s", "# \r\n");                                                                \
		mprint("%s", "# 1: ED2410            2: FS26             3:                   \r\n");  \
		mprint("%s", "# 4: MC33772C          5:                  6:                   \r\n");  \
		mprint("%s", "# 7:                   8:                  9:                   \r\n");  \
		mprint("%s", "# \r\n");                                                                \
		mprint("%s", "# 0: type size check   ~: Board reset      !: Device Infomation \r\n");  \
		mprint("%s", "# \r\n");                                                                \
		mprint("%s", "################### X: Exit #####################               \r\n");

	PRINT_COPYRIGHT();

    while (true) {
    	if( key == 'M' || key == ' ') { MENU(); }
    	mprint("%s", "Select> ");
		key = DUart_WaitCharBlocking();
		mprint("%c \r\n", key);

        switch (toupper(key)) {
            /* #### */
            case 'A': key = MNG_Bsp();     break;
            case 'B': key = MNG_Uart();    break;
            case 'C': key = MNG_Led();     break;
            case 'D': key = MNG_Adc();     break;
            case 'E': key = MNG_CAN();     break;
            case 'F': key = MNG_Gpio();    break;
            case 'G': key = MNG_SPI();     break;
            case 'H': key = MNG_Flash();   break;
            case 'I': key = MNG_Timer();   break;
            case 'J': break;

            /* #### */
            case '1': key = MNG_ED2410(); 	break;
            case '2': key = MNG_FS26();		break;
            case '3': break;
            case '4': key = MNG_MC33772C(); break;

            /* #### 특수 처리 */
            case '0': Manage_TypeSizeCheck(); break;
            case '~': Bsp_McuReset();         break;
            case '!': Manage_DeviceInfo();    break;
            case 'X': return; /* Exit */
            default: mprint("%s", "\t not define command \r\n"); break;
        }  /*  switch(toupper(key)) */
    } /*  while (true) */
#endif
}

static void Manage_TypeSizeCheck(void) {
    long long* p_longlong;
    char* p_char;
    int t_val = 1;
    char buffer[64];
    int buffer_int[4];
    double pi = 3.14f;

    mprint("%s", "\r\n");
    mprint("%s", "------------- Type size check ------------\r\n");

    mprint("char     : %d \r\n", sizeof(char));
    mprint("short    : %d \r\n", sizeof(short));
    mprint("int      : %d \r\n", sizeof(int));
    mprint("long     : %d \r\n", sizeof(long));
    mprint("long long: %d \r\n", sizeof(long long));
    mprint("float    : %d \r\n", sizeof(float));
    mprint("double   : %d \r\n", sizeof(double));
    mprint("%s", "\r\n");

    {
		uint8_t  *p1, *p2, p3;
		mprint("test size(uint8_t  *p1, *p2, p3;): %d, %d, %d \r\n", sizeof(p1), sizeof(p2), sizeof(p3));
    }
    mprint("double 3.14 print: %.2f \r\n", pi);

    mprint("p_longlong : %d , p_char  : %d \r\n", sizeof(p_longlong), sizeof(p_char));
    mprint("sizeof(buffer_char[64])   : %d \r\n", sizeof(buffer));
    mprint("sizeof(buffer_int[4])>    : %d \r\n", sizeof(buffer_int));

    mprint("sizeof(\"Model           : \") : %d \r\n", sizeof("Model           : "));
    mprint("strlen(\"Model           : \") : %d \r\n", strlen("Model           : "));

    memcpy(buffer, &t_val, sizeof(t_val));
    mprint("byte other(00 01) => buffer[ %02X, %02X ] \r\n", buffer[0], buffer[1]);

    mprint("%s", "\r\n");
    /* ex> UTC-(GMT+0) sec: 1627399339 (2021-07-27 15:22:19) */
	mprint("%s", "-----[Time Test] UTC-(GMT+0) sec: 1627399339 (2021-07-27 15:22:19)-----\r\n");
	{
		DATE_TIME dt = {2021, 07, 27, 15, 22, 19};
		uint32_t  sec = 1627399339;
		mprint("\t sizeof(time_t): %d \r\n", sizeof(time_t));
		Time_Init();
		mprint("%s", "\t Init() \r\n");
		mprint("\t    > %s [sec: %lu] \r\n", Time_GetStringFormat(Time_Get()), Time_DateTime2Second(Time_Get()));
		mprint("%s", "\r\n");
		mprint("%s", "\t SetSec(1627399339) \r\n");
		Time_SetSec(sec, 0);
		mprint("\t    > %s [sec: %lu] \r\n", Time_GetStringFormat(Time_Get()), Time_DateTime2Second(Time_Get()));
		mprint("%s", "\r\n");
		mprint("%s", "\t Set( DATE_TIME(2021-07-27 15:22:19) ) \r\n");
		Time_Set(&dt, 0);
		mprint("\t    > %s [sec: %lu] \r\n", Time_GetStringFormat(Time_Get()), Time_DateTime2Second(Time_Get()));
		mprint("%s", "\r\n");
		mprint("%s", "\t Second2DateTime(1627399339) \r\n");
		mprint("\t    > %s \r\n", Time_GetStringFormat(Time_Second2DateTime(sec)));
	}
    mprint("%s", "------------------------------------------\r\n");
    return;
}

static void Manage_DeviceInfo(void) {
	mprint("%s", "\r\n");
	mprint("%s", "------------- DeviceInfo ------------\r\n");
}
