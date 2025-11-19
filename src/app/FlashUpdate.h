/**
 * @file       FlashUpdate.h
 * @brief      업데이트 관련 저장 데이터
 * @author     HDC
 * @note
 * @date       2024.03.22
 *
*/
#pragma once
#include "../_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#pragma pack(push, 1)
typedef struct _UPDATE_SETt {
    uint32_t size;
    uint32_t init_code;
    uint32_t init_code_check;         /* 초기화 되었는지 검증 (반전코드) */
    uint8_t   __reserved[4];          /*  16byte(128bit) padding 맞추기 */
} UPDATE_SETt;
#pragma pack(pop)


/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern bool FlashUpdateApp_Erase(void);
extern bool FlashUpdateSave_Erase(void);
extern bool FlashUpdateCheck_Erase(void);

extern bool FlashUpdateApp_Write(uint32_t _offset, uint8_t* _data, uint32_t _length);
extern bool FlashUpdateSave_Write(uint32_t _offset, uint8_t* _data, uint32_t _length);

/* #### 부트로더에서 사용 */
extern uint32_t FlashUpdateApp_GetAddr(void);
extern bool FlashUpdateApp_IsExgist(void);
extern bool FlashUpdateMove_SaveToApp(uint32_t _size);

extern uint32_t FlashUpdateCheck_IsOn(void);
extern bool FlashUpdateCheck_Set(uint32_t _total);

/* ############################################################# */
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_FlashUpdate(void);
#endif
