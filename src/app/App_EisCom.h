/**
 * @file       App_EisCom.h
 * @brief      함수 설정
 * @author     HDC
 * @note
 * @date       2024.09.03
 * @change     2024.09.03 최초 생성
*/
#pragma once
#include "../_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern void EisCom_Init(void);
extern void EisCom_RunProcess(void);
extern bool EisCom_SendPacket(uint8_t _opcode, uint8_t* _data, uint16_t _length);


//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#if PRINT_MANAGER
#endif
