/**
 * @file       ProtocolCommon.h
 * @brief      프로토콜
 * @author     HDC
 * @note	   공통 프로토콜
 * @date       2023.12.05
 *
*/
#pragma once
#include "_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern void ProtocolCommon(uint8 _opcode, uint8* _pdata);
extern void ProtocolCommon_Update(uint8 _opcode, uint8* _pdata);

extern void Boot_JumpApplication(const uint32_t _addr);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
#endif
