/*
 * 2ED2410.c
 *
 *  Created on: 2023. 7. 11.
 *      Author: HANTA
 */


#include "ED2410.h"
#include "Siul2_Dio_Ip.h"
#include "Siul2_Port_Ip_Cfg.h"
/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */

extern bool ED2410_Init(void){
	Std_ReturnType eReturnValue = E_OK;

	if(eReturnValue == E_OK){
/* 		mprint("%s", "# 2ED2410 Init OK \r\n"); */
		return true;
	}
	else
	{
		mprint("%s", "# 2ED2410 Init Not OK \r\n");
		return false;
	}
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_ED2410(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "# 1:2ED2410 INB ON        2:2ED2410 INB OFF                 \r\n");
                mprint("%s", "# 3:2ED2410 INA ON        4:2ED2410 INA OFF                 \r\n");
                mprint("%s", "# 5:2ED2410 EN ON         6:2ED2410 EN OFF                 \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit ----------------- \r\n");
            } break;


            /* ##### */
            case 'T': break;
            case 'Y': break;
            case 'U': break;

            case 'G': break;
			case 'H': break;
			case 'J': break;
			case 'K': break;

            /* ##### */
			case 'A': break;
            case 'S': break;

            /* ##### */
            case '1':
				{
					Siul2_Dio_Ip_WritePin(C_FET_STATUS_PORT, C_FET_STATUS_PIN, ON);
				}
            	break;
            case '2':
				{
					Siul2_Dio_Ip_WritePin(C_FET_STATUS_PORT, C_FET_STATUS_PIN, OFF);
				}
            	break;
            case '3':
            	{
            		Siul2_Dio_Ip_WritePin(D_FET_STATUS_PORT, D_FET_STATUS_PIN, ON);
            	}
            		break;
            case '4':
            	{
            		Siul2_Dio_Ip_WritePin(D_FET_STATUS_PORT, D_FET_STATUS_PIN, OFF);
            	}
            	break;
            case '5':
            	{
            		Siul2_Dio_Ip_WritePin(EN_2ED2410_PORT, EN_2ED2410_PIN, ON);
            	}
            	break;
            case '6':
            	{
            		Siul2_Dio_Ip_WritePin(EN_2ED2410_PORT, EN_2ED2410_PIN, OFF);
            	}
            	break;


            /* ########################### */
            case 'X': return 'M';  /* Exit */
        } /*  switch(toupper(key)) */
        mprint("%s", "Select> ");
        key = DUart_WaitCharBlocking();
        mprint("%c \r\n", key);
    } /*  while( true ) */
}

/* ############################################################# end Manage */
#endif
