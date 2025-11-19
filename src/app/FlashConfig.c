#include "FlashConfig.h"
#include "../board/Flash.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
#define MAX_RETRY            3                     /* 최대 재시도 횟수 (저장 및 Load 시) */
#define INIT_CODE            INIT_CODE_COMMON32    /* 초기 검증코드 */
#define ADDR_START           ADDRF_TABLE_SET_START
#define ADDR_END             ADDRF_TABLE_SET_END
#define SECTOR_START         SECTOR_TABLE_SET_START
#define SECTOR_END           SECTOR_TABLE_SET_END
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
static bool FlashConfig_Erase(void)
{
	return Flash_Erase(SECTOR_START, SECTOR_END) ? true : false;
}

extern bool FlashConfig_Load(PK_FLASH* _pdst)
{
	uint16_t retry = MAX_RETRY;
	uint16_t crc;
	uint8_t* pdata = (uint8_t*)(ADDR_START);

	if( *((uint32_t*)pdata) != INIT_CODE )
		return false;
	while(retry--)
	{
		Flash_Read(ADDR_START, (uint8_t*)_pdst, sizeof(PK_FLASH));
		crc = CRC16_modbus((uint8_t*)_pdst, 0, sizeof(PK_FLASH) - 2);   /* -2 => crc */
		if( crc == _pdst->crc )
		{
			return true;
		}
		printlog("\t flash load error: %u \r\n", MAX_RETRY - retry);
	}
	return false;
}
extern bool FlashConfig_Save(PK_FLASH* _psrc)
{
	uint16_t retry = MAX_RETRY;
	uint32_t addr  = ADDR_START;

	while(retry--)
	{
		_psrc->init_check = INIT_CODE;
		_psrc->crc = CRC16_modbus((uint8_t*)_psrc, 0, sizeof(PK_FLASH) - 2);   /* -2 => crc */
		if( FlashConfig_Erase() )
		{
			if( Flash_Write(addr, (uint8_t*)_psrc, sizeof(PK_FLASH)) )
			{
				return true;
			}
		}
		printlog("\t flash save error: %u \r\n", MAX_RETRY - retry);
	}
	return false;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_FlashConfig(void) {
    char key = 'M';
    bool    ok = false;

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "# Q:      W:       E:  \r\n");
				mprint("%s", "# \r\n");
				mprint("%s", "# 0: Erase() \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
            } break;

            /* ##### */
            case '0':
				{
					ok = FlashConfig_Erase();
					mprint("\t Erase() - %s \r\n", ok ? "true" : "false");
				}
				break;

            /* ########################### */
            case 'X': return 'M';  /* Exit */
        } /*  switch(toupper(key)) */
        mprint("%s", "Select> ");
        key = DUart_WaitCharBlocking();
        mprint("%c \r\n", key);
    } /*  while( true ) */
}
/* ############################################################# end Manage */
#endif
