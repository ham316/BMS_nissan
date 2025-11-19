/**
 * @file       FlashConfig.h
 * @brief      설정 관련 저장 데이터
 * @author     HDC
 * @note
 * @date       2024.03.22
 *
*/
#pragma once
#include "../_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#pragma pack(push, 1)
#pragma pack(pop)

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool FlashConfig_Load(PK_FLASH* _pdst);
extern bool FlashConfig_Save(PK_FLASH* _psrc);


/* ############################################################# */
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_FlashConfig(void);
#endif
