/**
 * @file       FlashEis.h
 * @brief      EIS 관련 저장 데이터
 * @author     HDC
 * @note
 * @date       2024.03.22
 *
 *
 * 저장은 일단 2시간 마다 저장되게 하여 20년 이상 수명 보장 (추후> dflash는 섹터별로 십만회이므로 수명 최적화 해서 사용해야 한다.)
 * (24/2) * 365 * 20 = 87600 회 (십만회 기준: 22.83년)
*/
#pragma once
#include "../_global.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define MAX_FLASH_BMS_SOX        30

#pragma pack(push, 1)
typedef union _BMS_SOHt
{
	struct {
		float soc;         /* soc */
		float soh;         /* soh */
	}val;
	uint64_t __value;
}BMS_SOHt;

typedef struct _FLASH_BMSt
{
    uint16_t  init_code;              /* 초기화 되었는지 */
    uint16_t  init_code_check;        /* 초기화 되었는지 검증 (반전코드) */

    uint32_t  save_count;             /* (예비)   */
	double    total_sec;              /* 전체 시간 카운팅 되어야 한다. (예비)   */
	double    total_charge;           /* Ah 단위 (예비)            */
	double    total_discharge;        /* Ah 단위 (예비)            */
	float     soc;                    /* 100% */
	float     soh;                    /* 100% */

    uint8_t   length;                 /*  저장된 데이터 길이 */
    uint8_t   read_idx;               /*  읽기 시작 위치 queue의 tail */
    uint8_t   __reserved[4];          /*  16byte(128bit) padding 맞추기 */
    BMS_SOHt  buffer[MAX_FLASH_BMS_SOX];
    uint16_t  crc;
}FLASH_BMSt;
#pragma pack(pop)

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern FLASH_BMSt*  gp_FlashBms;       /* EIS 저장 데이터 */

extern bool FlashBms_Load(void);
extern bool FlashBms_Save(void);
extern bool FlashBms_Push( BMS_SOHt* _data );
extern BMS_SOHt* FlashBms_PopAt( uint8_t _index );
extern void FlashBms_PopAtBuffer(BMS_SOHt* _buffer, uint16_t _size);
extern bool FlashBms_Remove( uint8_t _count );



/* ############################################################# */
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_FlashEis(void);
#endif
