/**
 * @file       Flash.h
 * @brief      Flash 관련
 * @author     HDC
 * @note	   sector 단위 삭제 후 write 8192 단위이다.
 * @date       2023.05.08 최초
 * @change
 *             2023.05.08
*/
#pragma once
#include "../_global.h"


/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool Flash_Init(void);

//############################################### Flash 공통 관련
extern bool Flash_Erase(uint32_t _sectorStart, uint32_t _sectorEnd);
extern bool Flash_Write(uint32_t _addr, uint8_t* _pSrc, uint32_t _length);
extern bool Flash_Read(uint32_t _addr, uint8_t* _pDst, uint32_t _length);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Flash(void);
#endif


