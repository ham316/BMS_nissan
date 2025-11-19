#include "ConPC.h"

#include "board/Uart.h"
#include "board/Gpio.h"
#include "board/Can.h"
#include "Protocol.h"
#include "ProtocolCommon.h"
#include "app/_include.h"


/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
static int16_t Packet_Validation(uint8_t* _buffer, int16_t _length);
static void Packet_Parser(uint8* _buffer, uint16 _length);

static void Recv_OffsetRead(uint8_t* _pdata, uint16_t _len);
static void Recv_OffsetWrite(uint8_t* _pdata, uint16_t _len);
static void Recv_ErrorClear(uint8_t* _pdata, uint16_t _len);
static void Recv_Control_IG(uint8_t* _pdata, uint16_t _len);
static void Recv_Control_CmdClear(uint8_t* _pdata, uint16_t _len);
static void Recv_SetValueF8(uint8_t* _pdata, uint16_t _len);
static void Recv_ParameterRead(uint8_t* _pdata, uint16_t _len);
static void Recv_ParameterWrite(uint8_t* _pdata, uint16_t _len);
static void Recv_TableRead(uint8_t* _pdata, uint16_t _len);
static void Recv_TableWrite(uint8_t* _pdata, uint16_t _len);

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool ConPC_RunProcess(void)
{
	uint8_t rx_packet[CAN_PC_SIZE];
	int16_t len = CanPC_DataIsRx(rx_packet);
	if( len > 0 )
	{
		len = Packet_Validation(rx_packet, len);  /* g_can2idxLen로 처리한다.(패킷 실제 적용 길이) */
		if (len < 0) {
			if (len != E_PK_ERR_REMAIN)
			{
				TRACEerr("code: %d", len);
			}
		}
		if (len > 0)
		{
			Packet_Parser(rx_packet, len);
			return true;
		}
	} /*  if( len > 0 ) */
	return false;
}

static int16_t Packet_Validation(uint8_t* _buffer, int16_t _length)
{
	uint16_t total;
    uint16_t rx_crc, crc;

    if( _length <= 0 )
    	return E_PK_ERR_REMAIN;

	/* ## 1번째 STX 없으면 전체 삭제 */
    if( _buffer[0] != E_PK_STX )
    	return E_PK_ERR_FIND_STX;

    if( _length >= (int16_t)sizeof(PK_HEADERt) )
    {
    	PK_HEADERt* p_header = (PK_HEADERt*)_buffer;

    	total = p_header->length + 1;  /* +1 > STX(1) */
    	if (total > E_PK_MAX_PACKET_SIZE)
    		return E_PK_ERR_DATALENGTH;
    	if (_length >= total)
    	{
    		rx_crc = _buffer[total - 1] << 8 | _buffer[total - 2];
			crc    = CRC16_modbus(_buffer, 1, total - 3);  //1 = STX(1), -3 = STX(1), CRC(2) 위치
			if (crc != rx_crc) {
				TRACEerr("crc fail [rx:%04X, make:%04X]", rx_crc, crc);
				return E_PK_ERR_CHECKSUM;
			}
			return total;
    	}

		return E_PK_ERR_REMAIN;
    } /*  if( _length >= sizeof(PK_HEADERt) ) */

    return E_PK_ERR_REMAIN;
}
static void Packet_Parser(uint8* _buffer, uint16 _length)
{
	(void)_length;
    PK_HEADERt* p_header = (PK_HEADERt*)_buffer;
    uint8*      p_data   = _buffer + sizeof(PK_HEADERt);

    printlog("T>OP> [0x%02X] %s\r\n", p_header->opcode, E_PKars[p_header->opcode]);
    switch (p_header->opcode) {
        case E_PK_OP_NONE:
            break;

		case E_PK_OP_OFFSET_READ:
			Recv_OffsetRead(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_OFFSET_WRITE:
			Recv_OffsetWrite(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_ERROR_CLEAR:
			Recv_ErrorClear(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_CONTROL_IG:
//			Recv_Control_IG(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_CONTROL_CMD_CLEAR:
			Recv_Control_CmdClear(p_data, _length - sizeof(PK_HEADERt));
			break;
        case E_PK_OP_SET_VALUE_F8:
			Recv_SetValueF8(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_PARAMETER_READ:
			Recv_ParameterRead(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_PARAMETER_WRITE:
			Recv_ParameterWrite(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_TABLE_READ:
			Recv_TableRead(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_TABLE_WRITE:
			Recv_TableWrite(p_data, _length - sizeof(PK_HEADERt));
			break;
/*		case E_PK_OP_OFFSET_READ:
			Recv_OffsetRead(p_data, _length - sizeof(PK_HEADERt));
			break;
		case E_PK_OP_OFFSET_WRITE:
			Recv_OffsetWrite(p_data, _length - sizeof(PK_HEADERt));
			break;*/

        /* ##### [수정불가] 기본 프로토콜 */
        case E_PK_OP_PING:
        case E_PK_OP_VERSION:
        case E_PK_OP_RESTART:
        	ProtocolCommon(p_header->opcode, p_data);
			break;

			/* ############################# 업그레이드(아래 OP코드 절대 수정하면 안됨) */
		case E_PK_OP_UPDATE_START:
		/* case E_PK_OP_UPDATE_START_RES: break; */
		case E_PK_OP_UPDATE_DATA:
		/* case E_PK_OP_UPDATE_DATA_RES:  break; */
		case E_PK_OP_UPDATE_END:
		/* case E_PK_OP_UPDATE_END_RES:   break; */
			ProtocolCommon_Update(p_header->opcode, p_data);
			break;

        default:
            TRACEerr("TCP  not define opcode: %02X", p_header->opcode);
            break;
    }
}


/* ############################################################# 전송 관련 */
extern bool ConPC_SendPacket(uint8_t _opcode, uint8_t* _data, uint16_t _length)
{
	uint8_t tx_buffer[_length + sizeof(PK_HEADERt) + sizeof(PK_TAILt)];
	int32_t tx_len = PK_Make(tx_buffer, _opcode, _data, _length);
	int32_t send_idx = 0;
	int32_t can_idx = 0;

	while(send_idx < tx_len)
	{
		int32_t len = 8;
		if((send_idx + len) >= tx_len)
			len = tx_len - send_idx;

		CanPC_SendBuffer(CAN_PC_ID_COMMON + can_idx, (tx_buffer + send_idx), len);
		can_idx++;
		send_idx += len;
		/* Wait_ms(1); */
	}
	return true;
}


/* ############################################################# 수신 관련 */
static void Recv_ParameterRead(uint8_t* _pdata, uint16_t _len)
{
	(void)_pdata;
	(void)_len;

	ConPC_SendPacket(E_PK_OP_PARAMETER_READ, (uint8_t*)&ga_pkStore.flashset.Setting, sizeof(ga_pkStore.flashset.Setting));
}
static void Recv_ParameterWrite(uint8_t* _pdata, uint16_t _len)
{
	(void)_len;

	PK_SETTINGt* p_set = &ga_pkStore.flashset.Setting;
	memcpy(p_set, _pdata, sizeof(PK_SETTINGt));
	if( FlashConfig_Save(&ga_pkStore.flashset) )
	{
		Global_UseSettingRefresh();

		ConPC_SendPacket(E_PK_OP_PARAMETER_WRITE, (uint8_t*)p_set, sizeof(PK_SETTINGt));
	}
}

static void Recv_TableRead(uint8_t* _pdata, uint16_t _len)
{
	(void)_len;

	uint8_t   kind = _pdata[0];
	PK_FLASH* p_set = &ga_pkStore.flashset;
	int       xlen, ylen;
	if( kind >= ETB_COUNT ) return;

	uint8_t   buffer[ga_ETB[kind].pk_size + 3];
	uint8_t*  p_table = (uint8_t*)(buffer + 3);
	xlen = ga_ETB[kind].head.xlen;
	ylen = ga_ETB[kind].head.ylen;

	buffer[0] = kind;
	buffer[1] = p_set->tb_heads[kind].xlen;
	buffer[2] = p_set->tb_heads[kind].ylen;

	switch(kind)
	{
		case ETB_OCV:
			TB2F_GetS32_All((float*)p_set->tb_OCV,xlen, ylen, 10, 10000,  (int32_t*)p_table);
			break;
		case ETB_NTC:
			TB0F_GetU16_All((float*)p_set->tb_NTC,ylen,10,(uint16_t*)p_table);
			break;
/*		case ETB_FACTOR_TF:
			TB1F_GetS32_All((float*)p_set->tb_FACTOR_TF,ylen,10000,(int32_t*)p_table);
			break;
		case ETB_FACTOR_IF:
			TB1F_GetS32_All((float*)p_set->tb_FACTOR_IF,       ylen,  10000,           (int32_t*)p_table);
			break;
		case ETB_ACC_CA:
			TB1F_GetS32_All((float*)p_set->tb_ACC_CA,          ylen,  10000,           (int32_t*)p_table);
			break;
		case ETB_ACC_CB:
			TB1F_GetS32_All((float*)p_set->tb_ACC_CB,          ylen,  10000,           (int32_t*)p_table);
			break;
		case ETB_ACC_DA:
			TB1F_GetS32_All((float*)p_set->tb_ACC_DA,          ylen,  10000,           (int32_t*)p_table);
			break;
		case ETB_ACC_DB:
			TB1F_GetS32_All((float*)p_set->tb_ACC_DB,          ylen,  10000,           (int32_t*)p_table);
			break;
		case ETB_IR:
			TB2F_GetS32_All((float*)p_set->tb_IR,              xlen, ylen, 10, 10000,  (int32_t*)p_table);
			break;

		case ETB_TL_SOC:
			TB1F_GetS32_All((float*)p_set->tb_TL_SOC,          ylen,  100,             (int32_t*)p_table);
			break;
		case ETB_TL_TEMPER:
			TB1F_GetS32_All((float*)p_set->tb_TL_TEMPER,       ylen,  100,             (int32_t*)p_table);
			break;
		case ETB_CL_SOC:
			TB1F_GetS32_All((float*)p_set->tb_CL_SOC,          ylen,  100,             (int32_t*)p_table);
			break;
		case ETB_CL_TEMPER:
			TB1F_GetS32_All((float*)p_set->tb_CL_TEMPER,       ylen,  100,             (int32_t*)p_table);
			break;
		case ETB_CL_CRATE:
			TB1F_GetS32_All((float*)p_set->tb_CL_CRATE,        ylen,  100,             (int32_t*)p_table);
			break;

		case ETB_LM_PEAK_C:
			TB2S16_GetS16_All((int16_t*)p_set->tb_LM_PEAK_C,   xlen, ylen,             (int16_t*)p_table);
			break;
		case ETB_LM_CONT_C:
			TB2S16_GetS16_All((int16_t*)p_set->tb_LM_CONT_C,   xlen, ylen,             (int16_t*)p_table);
			break;
		case ETB_LM_PEAK_D:
			TB2S16_GetS16_All((int16_t*)p_set->tb_LM_PEAK_D,   xlen, ylen,             (int16_t*)p_table);
			break;
		case ETB_LM_CONT_D:
			TB2S16_GetS16_All((int16_t*)p_set->tb_LM_CONT_D,   xlen, ylen,             (int16_t*)p_table);
			break;*/

		default: return;
	} // switch(kind)

	ConPC_SendPacket(E_PK_OP_TABLE_READ, buffer, sizeof(buffer));
}
static void Recv_TableWrite(uint8_t* _pdata, uint16_t _len)
{
	uint8_t     kind = _pdata[0];
	PK_FLASH*   p_set = &(ga_pkStore.flashset);
	int         xlen, ylen;
	if( kind >= ETB_COUNT ) return;

	xlen = ga_ETB[kind].head.xlen;
	ylen = ga_ETB[kind].head.ylen;
	p_set->tb_heads[kind].xlen = _pdata[1];
	p_set->tb_heads[kind].ylen = _pdata[2];

	if( _len < (ga_ETB[kind].pk_size + 3) )   /* +3 => kind, xlen, ylen */
	{
		printlog("%s", "[ERROR] table length \r\n");
		return;
	}

	switch(kind)
	{
		case ETB_OCV:
			TB2F_SetS32_All((float*)p_set->tb_OCV,           xlen, ylen, 0.1, 0.0001, (int32_t*)(_pdata + 3));
			break;
		case ETB_NTC:
			TB0F_SetU16_All((float*)p_set->tb_NTC,                 ylen, 0.1,         (uint16_t*)(_pdata + 3));
			break;
		default: return;
	} /*  switch(kind) */

	if( FlashConfig_Save(&ga_pkStore.flashset) )
		ConPC_SendPacket(E_PK_OP_TABLE_WRITE, (uint8_t*)_pdata, _len);
}

static void Recv_OffsetRead(uint8_t* _pdata, uint16_t _len)
{
	(void)_pdata;
	(void)_len;

	ConPC_SendPacket(E_PK_OP_OFFSET_READ, (uint8_t*)ga_pkStore.flashset.PackOffset, sizeof(ga_pkStore.flashset.PackOffset));
}
static void Recv_OffsetWrite(uint8_t* _pdata, uint16_t _len)
{
	(void)_len;

	float* poffset = (float*)ga_pkStore.flashset.PackOffset;

	memcpy(poffset, _pdata, sizeof(ga_pkStore.flashset.PackOffset));
	if( FlashConfig_Save(&ga_pkStore.flashset) )
	{
		ConPC_SendPacket(E_PK_OP_OFFSET_WRITE, (uint8_t*)poffset, sizeof(ga_pkStore.flashset.PackOffset));
	}
}
static void Recv_ErrorClear(uint8_t* _pdata, uint16_t _len)
{
	(void)_pdata;
	(void)_len;

	App_DiagClear();
	ConPC_SendPacket(E_PK_OP_ERROR_CLEAR, NULL, 0);
}
static void Recv_Control_IG(uint8_t* _pdata, uint16_t _len)
{
	(void)_len;

	ga_pkStore.master.Status.IG = _pdata[0];
	ConPC_SendPacket(E_PK_OP_CONTROL_IG, &ga_pkStore.master.Status.IG, 1);
}
static void Recv_Control_CmdClear(uint8_t* _pdata, uint16_t _len)
{
	(void)_len;

	ga_pkStore.master.Status.CmdClear = _pdata[0];
	ConPC_SendPacket(E_PK_OP_CONTROL_CMD_CLEAR, &ga_pkStore.master.Status.CmdClear, 1);
}
static void Recv_SetValueF8(uint8_t* _pdata, uint16_t _len)
{
	(void)_len;

	PK_SET_VALUE_F8t* p_req = (PK_SET_VALUE_F8t*)_pdata;
	switch(p_req->kind)
	{
	case 0: /* soc only setting */
		AppSOC_OnlyResetSave(p_req->value);
		break;
	case 1: /* soc setting */
		AppSOC_ResetSave(p_req->value);
		break;
	case 2: /* soh setting */
		AppSOH_ResetSave(p_req->value);
		break;
	case 3: /* save bms 데이터 */
		FlashBms_Save();
		break;
	}

	ConPC_SendPacket(E_PK_OP_SET_VALUE_F8, _pdata, sizeof(PK_SET_VALUE_F8t));
}


/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
//############################################################# end Manage
