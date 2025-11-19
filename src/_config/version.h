/**
 * @file       version.h
 * @brief      버전 관리
 * @author     HDC
 * @note
 * @date       2024.04.15
 * @change
 *             
*/
#pragma once

#define VER_COMPILED_TIME  (__DATE__ " - "__TIME__)  /* ex> Feb 23 2018 - 14:16:12 */

#define VER_HW_MAJOR                1       /* 시작: 1.0.0 */
#define VER_HW_MINOR                0
#define VER_HW_PATCH                0
#define VER_FW_MAJOR                1       /* 시작: 1.0.0 */
#define VER_FW_MINOR                0
#define VER_FW_PATCH                3
#define VER_HW_2BYTE                ((VER_HW_MAJOR << 8) | (VER_HW_MINOR << 0))
#define VER_FW_2BYTE                ((VER_FW_MAJOR << 8) | (VER_FW_MINOR << 0))
#define VER_HW_FULL                 ((VER_HW_MAJOR << 16) | (VER_HW_MINOR << 8) | (VER_HW_PATCH << 0))
#define VER_FW_FULL                 ((VER_FW_MAJOR << 16) | (VER_FW_MINOR << 8) | (VER_FW_PATCH << 0))

#define PRINT_COPYRIGHT()     \
	printlog("%s", "\r\n");   \
	printlog("%s", "\r\n#############################################################");       \
	printlog("%s", "\r\n                                                            #");       \
	printlog("%s", "\r\n#   (C) COPYRIGHT 2024 Mintech & HKnC                       #");       \
	printlog("\r\n#       NXP CPU (Version %u.%u.%03u)         #", VER_FW_MAJOR, VER_FW_MINOR, VER_FW_PATCH); \
	printlog("%s", "\r\n                                                            #");       \
	printlog("%s", "\r\n#############################################################");       \
	printlog("%s", "\r\n\r\n");

#define PRINT_VERSION() \
	printlog("%s", "\r\n");   \
	printlog("H/W Ver. %u.%u.%03u \r\n", VER_HW_MAJOR, VER_HW_MINOR, VER_HW_PATCH); \
	printlog("F/W Ver. %u.%u.%03u \r\n", VER_FW_MAJOR, VER_FW_MINOR, VER_FW_PATCH); \
	printlog("Compile. %s \r\n", VER_COMPILED_TIME);                                \
	printlog("%s", "\r\n");

/* ##################################################################################  버전별 변경내역
* 2024.09.02 ~ [1.1.000]
  - BMS 코드 정리해서 다시 작성
  - HKNC측 필요성 못느낌 전체 정지 (2024-09-11)

* 2024.11.01 ~ [01.00.01]
  - CAN send 연결 안되었을시 블러킹 되는 문제(원래 항상 연결되었다고 보는 것인가?)

* 2025.03.19 [01.00.03]
  - SOC update 로직 변경 = 단순 전류 적산(SOH 포함되어 있지 않음, limit 100 ~ 0 %

* 2025.03.24 [01.00.04]
  - mode wakeup/sleep 적용 = limit soc 동작 포함 sleep,wakeup 동작 적용.

##################################################################################### */

/* ################################################################################## cf> 주의 및 문제점들

 ##################################################################################### */
