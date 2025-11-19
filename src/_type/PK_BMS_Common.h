/**
 * @file       PK_BMS_Common.h
 * @brief      BMS 공통 타입
 * @author     HDC
 * @note
 * @date       2024.11
 * @change
 *             
*/
#pragma once

typedef enum
{
    EF4_NORMAL  = 0,
	EF4_WARNING = 1,
	EF4_FAULT1  = 2,
	EF4_FAULT2  = 3,
	EF4_COUNT,
}EF4;

typedef enum
{
    EF3_NORMAL  = 0,
	EF3_WARNING = 1,
	EF3_FAULT1  = 2
}EF3;

typedef enum
{
    EE2_NORMAL = 0,
	EE2_ERROR  = 1
}EE2;

typedef enum
{
    EC2_NORMAL   = 0,
	EC2_WARNING  = 1
}EC2;

typedef enum
{
	E_CHARGE_STATUS_IDLE      = 0,
	E_CHARGE_STATUS_CHARGE    = 1,
	E_CHARGE_STATUS_DISCHARGE = 2
}E_CHARGE_STATUS;

typedef enum
{
	E_READY_OFF = 0,
	E_READY_ON  = 1
}E_READY;

typedef enum
{
	E_CELLBALANCING_STATUS_NONE               = 0,   /* 사용 안함 */
	E_CELLBALANCING_STATUS_LIMIT              = 1,   /* 과충전 방지 */
	E_CELLBALANCING_STATUS_LIMITandBANLANCING = 2    /* 과충전 & 밸런싱 */
}E_CELLBALANCING_STATUS;

typedef enum
{
	E_NORMAL = 0,
	E_ERROR  = 1
}__E_STATUS__;



