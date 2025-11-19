/*

 * SYS_Mode.c
 *
 *  Created on: 2024. 9. 25.
 *      Author: HANTA


#include <stdio.h>
#include <stdbool.h>

//system status define function
//상태 변이 function  to.(Standby)
//이전 상태 확인 및 천이 요청 상태에 따른 동작 정의
uint16_t real_status,last_status;
uint16_t Pack_status;
//Wake up timer
//App timer
//Sleep timer

//Master cmd
//pack status


Status Define
typedef enum {
    INITIAL,
    STANDBY,
    WAKE_UP_TRANSIENT,
    STARTING_CAN_WAKE_UP,
    SLEEP_TRANSIENT,
    SLEEP,
    APPLICATION,
    FAULT
} SystemState;

Timer Define
#define S1_WAKEUP_TIMEOUT 180  // WakeUp_timeout (단위: ms)
#define S2_APPLICATION_TIMEOUT 48  // APPLICATION_timeout (단위: ms)
#define S4_SLEEP_TIMEOUT 900  // SLEEP_timeout (단위: ms)


void SlaveCondition_Check(){
	uint16_t status;
//	fault유무, 전류 유무, == 1: accept sleep / 0: wake up
//	limit SOC range =<, wake up
	Pack_status=status;
}

uint16_t Timer_operation(uint16_t time){
	uint16_t end;
//	timer (time)

	return end;
}

//real time status check
void StatusChange_Check(){
	uint16_t temp_status;

}

//Status == Wakeup
//-> wait : sleep command & Slave condition=accept sleep
//-> Slave condition=Wakeup or wakeup command

//Status == Wake up transient
//-> Slave condition = (accept sleep & wake up command) or (Wtimer=s1 & ECU Frame)
//-> Slave condition == wake up
//->Slave condition == Accept sleep & Wtimer==S1 & no ECU Frame

//Status == Starting can wake up
//->appTimer=S2

//Status == Sleep transient
//-> wake up command or slave condition=wakeup * to wake up
//-> Slave condition == Acceptsleep & sleep command & Stimer=S4 * to sleep

//Status == Sleep
//->Can Interrupt
//->Slave condition = Wake up

//Status == Fault
*/
