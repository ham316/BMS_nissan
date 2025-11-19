/*
 * App_Sysmode.c
 *
 *  Created on: 2024. 9. 12.
 *      Author: HANTA
 */

//Standby mode check

//Wake up Transient
//	- SScon check
//	- Wtimer
//	- ECU frame
//Starting Can Wake up
//	- App timer
//Sleep Transient
//	- MWScmd
//	- SScon
//	- ECU frame

//Run mode check

//Fault mode check

#include "App_Sysmode.h"

// 상태 변수와 타이머
SystemState currentState = INITIAL;
bool canInterrupt = false;
bool ECUFrame = false;
bool IGN_signal = false;  // IGN 상태 (하이 또는 로우)
uint16_t WakeUp_timer = 0;
uint16_t APPLICATION_timer = 0;
uint16_t SLEEP_timer = 0;

// 전이 조건 플래그
bool SSCon_AcceptSleep = true;
bool SSCon_WakeUp = true;
bool MWSCmd_GoToSleep = true;
bool MWSCmd_WakeUp = true;
bool Fault = false;

/*bool SSCon_AcceptSleep = false;
bool SSCon_WakeUp = false;
bool MWSCmd_GoToSleep = false;
bool MWSCmd_WakeUp = false;
bool Fault = false;*/

void updateSystemState(int16_t _status_num) {
//    switch (currentState) {
    switch (_status_num) {
        case INITIAL:
            handleInitial();
            break;
        case STANDBY:
            handleStandby();
            break;
        case WAKE_UP_TRANSIENT:
            handleWakeUpTransient();
            break;
        case STARTING_CAN_WAKE_UP:
            handleStartingCanWakeUp();
            break;
        case SLEEP_TRANSIENT:
            handleSleepTransient();
            break;
        case SLEEP:
            handleSleep();
            break;
        case APPLICATION:
            handleApplication();
            break;
        case FAULT:
            handleFault();
            break;
    }
}

void Sleep_HW_Sequence(){
/*
 * Sleep sequence 동작
 * CAN Sleep -> SBC Sleep -> BMIC Sleep -> MCU Sleep
 */

//	CAN Sleep
//	Siul2_Dio_Ip_WritePin(CAN0_STB_PORT,CAN0_STB_PIN,0);

//	SBC Sleep
	Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_STANDBY);
//	Off the communication

//	BMIC Sleep
	MC33772C_Sleep();

//	MCU Sleep
//	Wkup_EnterStandby();

}

void Wakeup_HW_Sequence(){
	/*
	 * Application Sequence 동작
	 *
	 *------------------------------------------------------------------------------
	 *2025. 02. 19
	 *
	 * SC_1
	 * CAN BUS line Wake up*
	 * ==> CAN signal -> CAN error -> SBC on -> MCU on -> CAN T/R on -> BMIC on
	 *
	 * SC_2
	 * Self Wake up*
	 * ==> BMIC fault -> SBC on -> MCU on -> CAN T/R on -> BMIC on
	 *------------------------------------------------------------------------------
	 *
	 * 1. SBC Wakeup -> MCU Wakeup -> CAN T/R Wakeup -> BMIC Wakeup
	 * 2. BMIC wakeup -> SBC wakeup -> MCU wakeup -> CAN T/R wakeup
	 */
/* SC_1*/
//	SBC Wakeup
//	Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_STANDBY);
	Sbc_fs26_GotoInitFS();
	FS26_Init();

//	MCU Sleep
//	Wkup_EnterStandby();

//	CAN Wakeup
	Siul2_Dio_Ip_WritePin(CAN0_STB_PORT,CAN0_STB_PIN,1);

//	BMIC Wakeup
	MC33772C_Wakeup();
/*

 SC_2

//	BMIC Wakeup
//	MC33772C_Wakeup();

//	SBC Wakeup
//	Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_STANDBY);
	Sbc_fs26_GotoInitFS();
	FS26_Init();

//	MCU Sleep
	Wkup_EnterStandby();

//	CAN Wakeup
	Siul2_Dio_Ip_WritePin(CAN0_STB_PORT,CAN0_STB_PIN,1);
*/

}

// 초기 상태 처리
void handleInitial() {
    // 초기화 동작
    printf("Initial state: Hardware reset, starting WakeUp_timer\n");
    WakeUp_timer = 0;
    currentState = STANDBY;
}

// Standby 상태 처리
/*
 * System Standby 상태에서의 동작
 */

void handleStandby() {
    printf("Standby state\n");
    if (SSCon_WakeUp || MWSCmd_WakeUp) {
        currentState = WAKE_UP_TRANSIENT;
    } else if (SSCon_AcceptSleep && MWSCmd_GoToSleep && SLEEP_timer >= S4_SLEEP_TIMEOUT) {
        currentState = SLEEP;
    }
}

// Wake Up Transient 상태 처리
void handleWakeUpTransient() {
    printf("Wake Up Transient state\n");
    if (SSCon_WakeUp) {
        APPLICATION_timer = 0;
        currentState = STARTING_CAN_WAKE_UP;
    }
}

// Starting CAN Wake Up 상태 처리
void handleStartingCanWakeUp() {
    printf("Starting CAN Wake Up state\n");
    if (APPLICATION_timer >= S2_APPLICATION_TIMEOUT) {
        currentState = APPLICATION;
    }
}

// Sleep Transient 상태 처리
void handleSleepTransient() {
    printf("Sleep Transient state\n");
    if (ECUFrame) {
        SLEEP_timer = 0;
        currentState = STANDBY;
    } else if (MWSCmd_GoToSleep && SSCon_AcceptSleep) {
        SLEEP_timer = 0;
        currentState = SLEEP;
    }
}

// Sleep 상태 처리
void handleSleep() {
    printf("Sleep state\n");

    Sleep_HW_Sequence();

    if (SSCon_WakeUp || MWSCmd_WakeUp) {
        currentState = WAKE_UP_TRANSIENT;
    }
}

// Application 상태 처리
void handleApplication() {
    printf("Application state\n");
    if (Fault) {
        currentState = FAULT;
    }
//    else if (SSCon_AcceptSleep && MWSCmd_GoToSleep) {
//        SLEEP_timer = 0;
//        currentState = SLEEP_TRANSIENT;
//    }
    else{
    	Wakeup_HW_Sequence();
    }
}

// Fault 상태 처리
void handleFault() {
    printf("Fault state: CAN emission ON, Switch control\n");
    // Fault 상태의 동작 처리
}

// 타이머 업데이트 함수 (주기적으로 호출)
void updateTimers() {
    WakeUp_timer++;
    APPLICATION_timer++;
    SLEEP_timer++;
}

// 타이머 리셋 함수
void resetTimers() {
    WakeUp_timer = 0;
    APPLICATION_timer = 0;
    SLEEP_timer = 0;
}

