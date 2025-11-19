/*
 * FS26.h
 *
 *  Created on: 2023. 6. 21.
 *      Author: HANTA
 */

#pragma once
#include "../_global.h"
#include "CDD_Sbc_fs26.h"
#include "Lpspi_Ip_Types.h"
#include "Det.h"
#include "CDD_Sbc_fs26_Regs.h"
#include "../board/SpiUser.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
typedef struct SBC_Control
{
	uint8_t SBC_Run_Signal 	: 1;
	uint8_t SBC_Stanby     	: 1;    //1 - ON, 0 - OFF
	uint8_t SBC_WD_Disable 	: 1;
	uint8_t SBC_SW_Refresh 	: 1;
	uint8_t __reserved   : 4;
};



extern struct SBC_Control SBC_Control_temp;

extern bool FS26_Init(void);

//void WriteSBCControl(struct SBC_Control _SBC_data);
void WriteSBCControl(_SBC_data, _SBC_standby_data);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_FS26(void);
#endif




