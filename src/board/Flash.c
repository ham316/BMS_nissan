#include "Flash.h"
#include "C40_Ip.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
#define FLS_MASTER_ID                0u
#define SIZE_ABLE_WRITE              C40_DATA_SIZE_BYTES_U32

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
static bool Flash_EraseSector(uint32 _sector);

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool Flash_Init(void)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		singletone = true;
	}
	return true;
}
static bool Flash_EraseSector(uint32 _sector)
{
	C40_Ip_StatusType status;

	/* Unlock sector if needed */
	if ( C40_Ip_GetLock(_sector) == STATUS_C40_IP_SECTOR_PROTECTED ) {
		C40_Ip_ClearLock(_sector, FLS_MASTER_ID);
	}

	/* Erase sector */
	C40_Ip_MainInterfaceSectorErase(_sector, FLS_MASTER_ID);
	do {
		status = C40_Ip_MainInterfaceSectorEraseStatus();
	} while (STATUS_C40_IP_BUSY == status);

	return STATUS_C40_IP_BUSY != status ? true : false;
}

extern bool Flash_Erase(uint32_t _sectorStart, uint32_t _sectorEnd)
{
	for (uint32_t sector = _sectorStart; sector <= _sectorEnd; ++sector)
	{
		if( !Flash_EraseSector(sector) )
			return false;
	}
	return true;
}
extern bool Flash_Write(uint32_t _addr, uint8_t* _pSrc, uint32_t _length)
{
	C40_Ip_StatusType status;
	uint32 addr_s = _addr;

	for(uint32 offset = 0; offset < _length; ) {
		uint32 write_size = SIZE_ABLE_WRITE;
		if( _length - offset < SIZE_ABLE_WRITE )
			write_size = _length - offset;

		/* Write data */
		C40_Ip_MainInterfaceWrite(addr_s + offset, write_size, _pSrc + offset, FLS_MASTER_ID);
		do {
			status = C40_Ip_MainInterfaceWriteStatus();
		} while (STATUS_C40_IP_BUSY == status);

		/* Compare the data in memory with TxBuffer */
		status = C40_Ip_Compare(addr_s + offset, write_size, _pSrc + offset);
		if( status != STATUS_C40_IP_SUCCESS)
			return false;

		offset += write_size;
	}

	return true;
}
extern bool Flash_Read(uint32_t _addr, uint8_t* _pDst, uint32_t _length)
{
	uint8_t* pdata = (uint8_t*)(_addr);
	memcpy( _pDst, pdata, _length);
	return true;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
#define TEST_FLASH_SIZE    (SIZE_ABLE_WRITE * 2)    //256byte
extern char MNG_Flash(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
		case 'M':
		case ' ': {
			mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
			mprint("%s", "\r\n");
			mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
		} break;

            //###########################
            case 'X': return 'M';  //Exit
        } // switch(toupper(key))

        mprint("%s", "Select> ");
        key = DUart_WaitCharBlocking();
        mprint("%c \r\n", key);
    } // while( true )
}
//############################################################# end Manage
#endif
