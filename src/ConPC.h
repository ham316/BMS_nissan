/**
 * @file       ConPC.h
 * @brief      PC 관련 프로토콜 처리
 * @author     HDC
 * @note
 * @date       2023.06.26
 * @change     2023.06.26 최초
 */
#pragma once
#include "_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool ConPC_RunProcess(void);
extern bool ConPC_SendPacket(uint8 _opcode, uint8* _data, uint16 _length);


/* ############################################################# */
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
#endif
