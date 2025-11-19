#include "FlashUpdate.h"
#include "../board/Flash.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
#define MAX_RETRY            3                     /* 최대 재시도 횟수 (저장 및 Load 시) */
#define INIT_CODE            INIT_CODE_COMMON32    /* 초기 검증코드 */
#define APP_ADDR_START       ADDRF_APPLICATION_START
#define APP_ADDR_END         ADDRF_APPLICATION_END
#define APP_SECTOR_START     SECTOR_APPLICATION_START
#define APP_SECTOR_END       SECTOR_APPLICATION_END

#define SAVE_ADDR_START      ADDRF_UPDATER_START
#define SAVE_ADDR_END        ADDRF_UPDATER_END
#define SAVE_SECTOR_START    SECTOR__UPDATER_START
#define SAVE_SECTOR_END      SECTOR__UPDATER_END

#define CHK_ADDR_START       ADDRF_BOOT_SET_START
#define CHK_ADDR_END         ADDRF_BOOT_SET_END
#define CHK_SECTOR_START     SECTOR_BOOT_SET_START
#define CHK_SECTOR_END       SECTOR_BOOT_SET_END
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool FlashUpdateApp_Erase(void)
{
	return Flash_Erase(APP_SECTOR_START, APP_SECTOR_END) ? true : false;
}
extern bool FlashUpdateSave_Erase(void)
{
	return Flash_Erase(SAVE_SECTOR_START, SAVE_SECTOR_END) ? true : false;
}
extern bool FlashUpdateCheck_Erase(void)
{
	return Flash_Erase(CHK_SECTOR_START, CHK_SECTOR_END) ? true : false;
}

extern bool FlashUpdateApp_Write(uint32_t _offset, uint8_t* _data, uint32_t _length)
{
	uint32_t addr = APP_ADDR_START;
	return Flash_Write(addr + _offset, (uint8_t *)_data, _length) ? true : false;
}
extern bool FlashUpdateSave_Write(uint32_t _offset, uint8_t* _data, uint32_t _length)
{
	uint32_t addr = SAVE_ADDR_START;
	return Flash_Write(addr + _offset, (uint8_t *)_data, _length) ? true : false;
}

/* #### 부트로더에서 사용 */
extern uint32_t FlashUpdateApp_GetAddr(void)
{
	return APP_ADDR_START;
}
extern bool FlashUpdateApp_IsExgist(void)  /* App가 올라가 있는지 체크 */
{
	uint32_t* pdata = (uint32_t*)(APP_ADDR_START);
	if( pdata[0] == 0x5AA55AA5)
		return true;
	return false;
}
extern bool FlashUpdateMove_SaveToApp(uint32_t _size)
{
	uint8_t* pdata = (uint8_t*)(SAVE_ADDR_START);

	FlashUpdateApp_Erase();
	for (uint32_t ii = 0; ii < _size;)
	{
		printlog(" offset: %lu \r\n", ii);
		if( !FlashUpdateApp_Write( ii, pdata + ii, 2048) )  /* 간단히 무조건 2048 단위로 처리 */
		{
			printlog("%s", "\t write fail \r\n");
			return false;
		}
		ii += 2048;
	}
	return true;
}

extern uint32_t FlashUpdateCheck_IsOn(void)
{
	uint8_t* ptr = (uint8_t*)(CHK_ADDR_START);
	UPDATE_SETt* pdt = (UPDATE_SETt*)ptr;
	if( pdt->init_code == INIT_CODE && (pdt->init_code & pdt->init_code_check) == 0 )
		return pdt->size;
	return 0;
}
extern bool FlashUpdateCheck_Set(uint32_t _total)
{
	uint32_t addr = CHK_ADDR_START;
	UPDATE_SETt dt;
	dt.size = _total;
	dt.init_code = INIT_CODE;
	dt.init_code_check = ~(dt.init_code);

	if( FlashUpdateCheck_Erase() )
	{
		if( Flash_Write(addr, (uint8_t *)(&dt), sizeof(UPDATE_SETt)) )
			return true;
	}
	return false;
}





/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_FlashUpdate(void) {
    char key = 'M';
    bool    ok = false;

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "# Q:      W:       E:  \r\n");
				mprint("%s", "# \r\n");
				mprint("%s", "# 0: SaveErase()    9: CheckErase() \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
            } break;

            /* ##### */
            case '0':
				{
					ok = FlashUpdateSave_Erase();
					mprint("\t FlashUpdateSave_Erase() - %s \r\n", ok ? "true" : "false");
				}
				break;
            case '9':
				{
					ok = FlashUpdateCheck_Erase();
					mprint("\t FlashUpdateCheck_Erase() - %s \r\n", ok ? "true" : "false");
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
