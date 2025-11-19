#include "ProtocolCommon.h"
#include "Protocol.h"
#include "board/Bsp.h"
#include "app/FlashUpdate.h"
#include "ConPC.h"

#include "S32K324_SCB.h"
#define SendPacket   ConPC_SendPacket

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
#define	STDBYRAM_START		0x20400000
#define	STDBYRAM_END		0x2044FFFF
#define STDBYRAM_SIZE		(STDBYRAM_END - STDBYRAM_START)

static void Boot_InitRam(void)
{
	uint32_t	cnt;
	uint64_t	*pDest;

    cnt = (( uint32_t)(STDBYRAM_SIZE)) / 8U;
    pDest = (uint64_t *)(STDBYRAM_START);
    while (cnt--)
    {
		*pDest = (uint64_t)0x00;
		pDest++;
    }
}
extern void Boot_JumpApplication(const uint32_t _addr)
  {
	//Boot_InitRam();
	uint32_t appEntry, appStack;
  	static void (*jump_to_application)(void);

    appStack = *((uint32_t *)(_addr));
    appEntry = *((uint32_t *)(_addr + 4));
  	jump_to_application = (void (*)(void))appEntry;

  	__asm volatile ("cpsid i" : : : "memory");
  	S32_SCB->VTOR = (uint32_t)_addr;

  	//__asm volatile ("MSR msp, %0\n" : : "r" (appStack) : "memory");
  	//__asm volatile ("MSR psp, %0\n" : : "r" (appStack) : "memory");

  	jump_to_application();
}


extern void ProtocolCommon(uint8 _opcode, uint8* _pdata)
{
	(void)_pdata;

	switch (_opcode)
	{
		//##### [수정불가] 기본 프로토콜
		case E_PK_OP_PING:
			{
				PK_PINGt res;
				res.status = 0;
				SendPacket(E_PK_OP_PING, (uint8 *)&res, sizeof(res));
			}
			break;
		case E_PK_OP_VERSION:
			{
				PK_VERSIONt res;
				res.version_hw = VER_HW_2BYTE;
				res.version_fw = VER_FW_2BYTE;
				SendPacket(E_PK_OP_VERSION, (uint8 *)&res, sizeof(res));
			}
			break;
		case E_PK_OP_RESTART:
			{
				PK_RESETt res;
				res.status = 0;
				SendPacket(E_PK_OP_RESTART, (uint8 *)&res, sizeof(res));
				Wait_sec(1);
				Bsp_McuReset();
			}
			break;
	} // switch (_opcode)
}


//## 검증위해 업데이트 관련 사이즈 유지해준다.
static uint32 gUpdate_total;
static uint32 gUpdate_size;
extern void ProtocolCommon_Update(uint8 _opcode, uint8* _pdata)
{
    switch (_opcode)
    {

		//##### [수정불가] 업데이트 관련
		case E_PK_OP_UPDATE_START: {
			PK_UPDATE_START_REQt *req = (PK_UPDATE_START_REQt *)_pdata;
			PK_UPDATE_START_RESt res;
			ga_Global.tick_update = Systick_Get();

			gUpdate_total = req->size_total;
			gUpdate_size  = 0;

			res.size_total = req->size_total;
			if( FlashUpdateSave_Erase() )
				res.status = SUCCESS;
			else
				res.status = FAIL;

			TRACE("update start> total:%lu, status:%s", res.size_total, res.status == SUCCESS ? "OK" : "FAIL");
			SendPacket(E_PK_OP_UPDATE_START_RES, (uint8 *)&res, sizeof(res));
		} break;

		case E_PK_OP_UPDATE_DATA: {
			PK_UPDATE_DATA_REQt *req = (PK_UPDATE_DATA_REQt *)_pdata;
			PK_UPDATE_DATA_RESt res;
			ga_Global.tick_update = Systick_Get();

			//# 최소한의 유효성 검사
			if( gUpdate_total == req->size_total && gUpdate_size <= req->size_send )
			{
				if( req->size_data < 896 )
				{
					uint8_t tbuffer[896];
					memset(tbuffer, 0xFF, sizeof(tbuffer));
					memcpy(tbuffer, _pdata + sizeof(PK_UPDATE_DATA_REQt), req->size_data);
					if ( FlashUpdateSave_Write(gUpdate_size, tbuffer, 896) )
					{
						gUpdate_size = req->size_send; //재전송을 대비해서 req->size_data를 누적해서 더해서는 안된다.

						res.size_total = req->size_total;
						res.size_send  = req->size_send;

						SendPacket(E_PK_OP_UPDATE_DATA_RES, (uint8 *)&res, sizeof(res));
						TRACE("update0 data> total:%lu, send:%lu, data:%u", req->size_total, req->size_send, req->size_data);
					}
					else {
						TRACEerr("%s", "update0 data> flash bank2 write");
					}
				}
				else
				{
					if ( FlashUpdateSave_Write(gUpdate_size, _pdata + sizeof(PK_UPDATE_DATA_REQt), req->size_data) )
					{
						gUpdate_size = req->size_send; //재전송을 대비해서 req->size_data를 누적해서 더해서는 안된다.

						res.size_total = req->size_total;
						res.size_send  = req->size_send;

						SendPacket(E_PK_OP_UPDATE_DATA_RES, (uint8 *)&res, sizeof(res));
						TRACE("update data> total:%lu, send:%lu, data:%u", req->size_total, req->size_send, req->size_data);
					}
					else {
						TRACEerr("%s", "update data> flash bank2 write");
					}
				}
			}
			else {
				TRACEerr("update data> total[%lu, rx:%lu], size[%lu, rx:%lu]", gUpdate_total, req->size_total, gUpdate_size, req->size_send);
			}
		} break;
		case E_PK_OP_UPDATE_END: {
			PK_UPDATE_END_REQt *req = (PK_UPDATE_END_REQt *)_pdata;
			PK_UPDATE_END_RESt res;

			if( gUpdate_total == req->size_total && gUpdate_size == gUpdate_total )
			{
				if( FlashUpdateCheck_Set(gUpdate_total) )
					res.status = SUCCESS;
				else
					res.status = FAIL;

				SendPacket(E_PK_OP_UPDATE_END_RES, (uint8 *)&res, sizeof(res));
				TRACE("Update Success: %lu \r\nRebooting...", gUpdate_total);
				Wait_sec(1);
				Bsp_McuReset();
			}
			else {
				TRACEerr("update end> total[%lu, rx:%lu], size[%lu]", gUpdate_total, req->size_total, gUpdate_size);
			}
			ga_Global.tick_update = 0;
		} break;
    } // switch (_opcode)
}
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
//############################################################# end Manage
#endif
