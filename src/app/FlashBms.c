#include "FlashBms.h"
#include "../board/Flash.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
#define MAX_RETRY            3                   /* 최대 재시도 횟수 (저장 및 Load 시) */
#define INIT_CODE            INIT_CODE_COMMON    /* 초기 검증코드 */
#define ADDR_START           ADDRF_BMS_SET_START
#define ADDR_END             ADDRF_BMS_SET_END
#define SECTOR_START         SECTOR_BMS_SET_START
#define SECTOR_END           SECTOR_BMS_SET_END

static FLASH_BMSt g_FlashBms;
FLASH_BMSt* gp_FlashBms = &g_FlashBms;

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
static bool FlashBms_Erase(void)
{
	return Flash_Erase(SECTOR_START, SECTOR_END) ? true : false;
}
extern bool FlashBms_Load(void)
{
	uint16_t retry = MAX_RETRY;

    /* 1. Flash 에 저장된 데이터 가 있는가? 최초 시작 코드 검사( 만약 코드가 잘못 되었으면 다시 한번 시도해 봐야 하는가? ) */
    /* 1-1. 만약 최초라면 데이터 초기화 해준다. */
    /* 2. 전체 데이터 읽어오기 */
    /* 3. CRC 검사해서 틀리면 3번정도 다시 읽어서 검사, 3번 다 틀리면 데이터 없음으로 간주 */
    /* 4. 정상 읽었으면 true, 읽은 데이터 없으면 false 이면서 최초라는 소리다. */

	while(retry--)
    {
        Flash_Read(ADDR_START, (uint8_t*)gp_FlashBms, sizeof(FLASH_BMSt));
        if( gp_FlashBms->crc == CRC16_modbus((uint8_t*)gp_FlashBms, 0, sizeof(FLASH_BMSt) - 2) )
        {
            if( gp_FlashBms->init_code == INIT_CODE && (gp_FlashBms->init_code & gp_FlashBms->init_code_check) == 0 )
                return true;
            else
                break;
        }
        TRACE("\t [ERROR] FlashBms_Load() retry %u \r\n", MAX_RETRY - retry);
    }

    /* 초기화가 된적이 없거나 에러이면 초기화 해주어야 한다. */
    /* cf> 따로 저장은 하지 않는다. 추후 저장 시점에 저장 될 것이므로  ==> 그냥 바로 저장해준다. */
    memset(gp_FlashBms, 0x00, sizeof(FLASH_BMSt));
    gp_FlashBms->init_code       = INIT_CODE;
    gp_FlashBms->init_code_check = ~gp_FlashBms->init_code;

    gp_FlashBms->soc = 100.0f;
    gp_FlashBms->soh = 100.0f;

    FlashBms_Save();
    return false;
}
extern bool FlashBms_Save(void)
{
	uint16_t retry = MAX_RETRY;

	gp_FlashBms->save_count += 1;
    gp_FlashBms->crc = CRC16_modbus((uint8_t*)gp_FlashBms, 0, sizeof(FLASH_BMSt) - 2); /* -2 = crc */
    while(retry--)
	{
		FlashBms_Erase();
		if( Flash_Write(ADDR_START, (uint8_t*)gp_FlashBms, sizeof(FLASH_BMSt)) )
			return true;

		TRACE("\t [ERROR] FlashBms_Save() retry %u \r\n", MAX_RETRY - retry);
	}

	return false;
}
extern bool FlashBms_Push( BMS_SOHt* _data )
{
    /* 최대값이면 하나 삭제한다. 꽉차있으면 오래된 것부터 삭제됨 */
    if( gp_FlashBms->length >= MAX_FLASH_BMS_SOX )
    {
        gp_FlashBms->read_idx =  (gp_FlashBms->read_idx + 1) % MAX_FLASH_BMS_SOX;
        gp_FlashBms->length   -= 1;
    }

    memcpy( &(gp_FlashBms->buffer[(gp_FlashBms->read_idx + gp_FlashBms->length) % MAX_FLASH_BMS_SOX]), _data, sizeof(BMS_SOHt));
    gp_FlashBms->length++;

   return FlashBms_Save();
}
extern BMS_SOHt* FlashBms_PopAt( uint8_t _index )
{
    return &(gp_FlashBms->buffer[(gp_FlashBms->read_idx + _index) % MAX_FLASH_BMS_SOX]);
}
extern void FlashBms_PopAtBuffer(BMS_SOHt* _buffer, uint16_t _size)
{
	uint16_t idx;
	for (idx = 0; idx < _size; ++idx)
		_buffer[idx] = gp_FlashBms->buffer[(gp_FlashBms->read_idx + idx) % MAX_FLASH_BMS_SOX];
	return;
}
extern bool FlashBms_Remove( uint8_t _count )
{
    if( gp_FlashBms->length > _count )
    {
        gp_FlashBms->read_idx =  (gp_FlashBms->read_idx + _count) % MAX_FLASH_BMS_SOX;
        gp_FlashBms->length  -= _count;
    }
    else
    {
        gp_FlashBms->length   = 0;
    }

    return FlashBms_Save();
}


/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_FlashBms(void) {
    char key = 'M';

    bool    ok = false;
	uint8_t ii, count, item_cnt = 0;

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "# Q: FlashBms_Load()    W: FlashBms_View      E: FlashBms_Push(BMS_SOHt*)  \r\n");
				mprint("%s", "# \r\n");
				mprint("%s", "# 1: Bms_Remove(1)     2: Bms_Remove(2)     3: Bms_Remove(3)  \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
            } break;

            /* ##### */
            case 'Q':
				{
					ok = FlashBms_Load();
					mprint("\t FlashBms_Load() - %s \r\n", ok ? "true" : "false");
				}
				break;
            case 'W':
				{
					count = gp_FlashBms->length;
					mprint("\t FlashEisView - count: %d \r\n", count);
					for(ii=0; ii<count; ++ii)
					{
						BMS_SOHt* pdt = FlashBms_PopAt(ii);

						mprint("\t ============================ data read index %d \r\n", ii );

						/* ## print */
						mprint("\t soc: %.2f, soh: %.2f \r\n", (double)pdt->val.soc, (double)pdt->val.soh);
					}
				}
				break;
            case 'E':
				{
					BMS_SOHt dt;
					item_cnt += 1;
					dt.val.soc = 80.0 + ((item_cnt % 30) * 0.1);
					dt.val.soh = 70.0 + ((item_cnt % 30) * 0.1);
					ok = FlashBms_Push( &dt );
					mprint("\t FlashBms_Push() - %s \r\n", ok ? "true" : "false");
				}
				break;

			/* ##### */
            case '1': ok = FlashBms_Remove(1); mprint("\t Bms_Remove(1) - %s \r\n", ok ? "true" : "false"); break;
			case '2': ok = FlashBms_Remove(2); mprint("\t Bms_Remove(2) - %s \r\n", ok ? "true" : "false"); break;
			case '3': ok = FlashBms_Remove(3); mprint("\t Bms_Remove(3) - %s \r\n", ok ? "true" : "false"); break;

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
