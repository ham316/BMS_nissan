/**
 * @file       my_crc.h
 * @brief      util의 crc 모아둠
 * @author     HDC
 * @note      
 * @date       2024.04.15
 * @change
*/
#pragma once
#include "../my_type.h"

#define ENABLE_CRC16_XMODEM             (0)
#define ENABLE_CRC16_XMODEM_LONG        (0)
#define ENABLE_CRC16_CCITT              (0)
#define ENABLE_CRC16_MODBUS             (1)
#define ENABLE_CRC8_CHECKSUM            (0)
#define ENABLE_CRC8_CHECKSUM_NOT        (0)
#define ENABLE_CRC8_CHECKSUM_XOR        (0)
#define ENABLE_CRC8_SHT75               (0)

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
#if ENABLE_CRC16_XMODEM
	extern uint16_t CRC16_xmodem(uint8_t* _buffer, int16_t _start_idx, int16_t _length);
#endif
#if ENABLE_CRC16_XMODEM_LONG
	extern uint16_t CRC16_xmodemLong(uint8_t* _buffer, uint16_t _start_crc, int32_t _start_idx, int32_t _length);
#endif
#if ENABLE_CRC16_CCITT
	extern uint16_t CRC16_ccitt(uint8_t* _buffer, int16_t _start_idx, int16_t _length);
#endif
#if ENABLE_CRC16_MODBUS
	extern uint16_t CRC16_modbus(uint8_t* _buffer, int16_t _start_idx, int16_t _length);
#endif

#if ENABLE_CRC8_CHECKSUM
	extern uint8_t CRC8_checksum(uint8_t* _buffer, int16_t _start_idx, int16_t _length);
#endif
#if ENABLE_CRC8_CHECKSUM_NOT
	extern uint8_t CRC8_checksumNot(uint8_t* _buffer, int16_t _start_idx, int16_t _length);
#endif
#if ENABLE_CRC8_CHECKSUM_XOR
	extern uint8_t CRC8_checkXOR(uint8_t* _buffer, int16_t _start_idx, int16_t _length);
#endif
#if ENABLE_CRC8_SHT75
	extern uint8_t CRC8_sht75(uint8_t _cmd, uint8_t* _buffer, int16_t _start_idx, int16_t _length);
#endif
