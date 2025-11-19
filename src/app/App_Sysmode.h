/*
 * App_Sysmode.h
 *
 *  Created on: 2024. 9. 12.
 *      Author: HANTA
 */
#include <stdio.h>
#include <stdbool.h>
#include "../sensor/FS26.h"
#include "../sensor/MC33772C.h"
#include "wkup.h"
#include "App_FetCntl.h"
#include "Power_Ip.h"

#include "App_Analog_sensing.h"
#include "App_Cell_Balancing.h"
#include "App_Diag.h"
#include "App_SOC.h"
#include "App_EisCom.h"
#include "../Protocol.h"

// 상태 정의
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

// 타이머 정의
#define S1_WAKEUP_TIMEOUT 180  // WakeUp_timeout (단위: ms)
#define S2_APPLICATION_TIMEOUT 48  // APPLICATION_timeout (단위: ms)
#define S4_SLEEP_TIMEOUT 900  // SLEEP_timeout (단위: ms)

void handleInitial(void);
void handleStandby(void);
void handleWakeUpTransient(void);
void handleStartingCanWakeUp(void);
void handleSleepTransient(void);
void handleSleep(void);
void handleApplication(void);
void handleFault(void);
void updateTimers(void);
void resetTimers(void);
void Sleep_HW_Sequence(void);
void Wakeup_HW_Sequence(void);

void updateSystemState(int16_t _status_num);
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
