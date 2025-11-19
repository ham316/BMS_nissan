#include "my_crc.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */

#if ENABLE_CRC16_XMODEM || ENABLE_CRC16_XMODEM_LONG || ENABLE_CRC16_CCITT
/* ######################################################################### CRC16 - XMODEM, CCITT */
static uint16_t TABLE_POLYNOMIAL_CRC16[256] =
{
      0x0000 ,0x1021 ,0x2042 ,0x3063 ,0x4084 ,0x50A5 ,0x60C6 ,0x70E7   /* 000 ~ 007 */
     ,0x8108 ,0x9129 ,0xA14A ,0xB16B ,0xC18C ,0xD1AD ,0xE1CE ,0xF1EF   /* 008 ~ 015 */
     ,0x1231 ,0x0210 ,0x3273 ,0x2252 ,0x52B5 ,0x4294 ,0x72F7 ,0x62D6   /* 016 ~ 023 */
     ,0x9339 ,0x8318 ,0xB37B ,0xA35A ,0xD3BD ,0xC39C ,0xF3FF ,0xE3DE   /* 024 ~ 031 */
     ,0x2462 ,0x3443 ,0x0420 ,0x1401 ,0x64E6 ,0x74C7 ,0x44A4 ,0x5485   /* 032 ~ 039 */
     ,0xA56A ,0xB54B ,0x8528 ,0x9509 ,0xE5EE ,0xF5CF ,0xC5AC ,0xD58D   /* 040 ~ 047 */
     ,0x3653 ,0x2672 ,0x1611 ,0x0630 ,0x76D7 ,0x66F6 ,0x5695 ,0x46B4   /* 048 ~ 055 */
     ,0xB75B ,0xA77A ,0x9719 ,0x8738 ,0xF7DF ,0xE7FE ,0xD79D ,0xC7BC   /* 056 ~ 063 */
     ,0x48C4 ,0x58E5 ,0x6886 ,0x78A7 ,0x0840 ,0x1861 ,0x2802 ,0x3823   /* 064 ~ 071 */
     ,0xC9CC ,0xD9ED ,0xE98E ,0xF9AF ,0x8948 ,0x9969 ,0xA90A ,0xB92B   /* 072 ~ 079 */
     ,0x5AF5 ,0x4AD4 ,0x7AB7 ,0x6A96 ,0x1A71 ,0x0A50 ,0x3A33 ,0x2A12   /* 080 ~ 087 */
     ,0xDBFD ,0xCBDC ,0xFBBF ,0xEB9E ,0x9B79 ,0x8B58 ,0xBB3B ,0xAB1A   /* 088 ~ 095 */
     ,0x6CA6 ,0x7C87 ,0x4CE4 ,0x5CC5 ,0x2C22 ,0x3C03 ,0x0C60 ,0x1C41   /* 096 ~ 103 */
     ,0xEDAE ,0xFD8F ,0xCDEC ,0xDDCD ,0xAD2A ,0xBD0B ,0x8D68 ,0x9D49   /* 104 ~ 111 */
     ,0x7E97 ,0x6EB6 ,0x5ED5 ,0x4EF4 ,0x3E13 ,0x2E32 ,0x1E51 ,0x0E70   /* 112 ~ 119 */
     ,0xFF9F ,0xEFBE ,0xDFDD ,0xCFFC ,0xBF1B ,0xAF3A ,0x9F59 ,0x8F78   /* 120 ~ 127 */
     ,0x9188 ,0x81A9 ,0xB1CA ,0xA1EB ,0xD10C ,0xC12D ,0xF14E ,0xE16F   /* 128 ~ 135 */
     ,0x1080 ,0x00A1 ,0x30C2 ,0x20E3 ,0x5004 ,0x4025 ,0x7046 ,0x6067   /* 136 ~ 143 */
     ,0x83B9 ,0x9398 ,0xA3FB ,0xB3DA ,0xC33D ,0xD31C ,0xE37F ,0xF35E   /* 144 ~ 151 */
     ,0x02B1 ,0x1290 ,0x22F3 ,0x32D2 ,0x4235 ,0x5214 ,0x6277 ,0x7256   /* 152 ~ 159 */
     ,0xB5EA ,0xA5CB ,0x95A8 ,0x8589 ,0xF56E ,0xE54F ,0xD52C ,0xC50D   /* 160 ~ 167 */
     ,0x34E2 ,0x24C3 ,0x14A0 ,0x0481 ,0x7466 ,0x6447 ,0x5424 ,0x4405   /* 168 ~ 175 */
     ,0xA7DB ,0xB7FA ,0x8799 ,0x97B8 ,0xE75F ,0xF77E ,0xC71D ,0xD73C   /* 176 ~ 183 */
     ,0x26D3 ,0x36F2 ,0x0691 ,0x16B0 ,0x6657 ,0x7676 ,0x4615 ,0x5634   /* 184 ~ 191 */
     ,0xD94C ,0xC96D ,0xF90E ,0xE92F ,0x99C8 ,0x89E9 ,0xB98A ,0xA9AB   /* 192 ~ 199 */
     ,0x5844 ,0x4865 ,0x7806 ,0x6827 ,0x18C0 ,0x08E1 ,0x3882 ,0x28A3   /* 200 ~ 207 */
     ,0xCB7D ,0xDB5C ,0xEB3F ,0xFB1E ,0x8BF9 ,0x9BD8 ,0xABBB ,0xBB9A   /* 208 ~ 215 */
     ,0x4A75 ,0x5A54 ,0x6A37 ,0x7A16 ,0x0AF1 ,0x1AD0 ,0x2AB3 ,0x3A92   /* 216 ~ 223 */
     ,0xFD2E ,0xED0F ,0xDD6C ,0xCD4D ,0xBDAA ,0xAD8B ,0x9DE8 ,0x8DC9   /* 224 ~ 231 */
     ,0x7C26 ,0x6C07 ,0x5C64 ,0x4C45 ,0x3CA2 ,0x2C83 ,0x1CE0 ,0x0CC1   /* 232 ~ 239 */
     ,0xEF1F ,0xFF3E ,0xCF5D ,0xDF7C ,0xAF9B ,0xBFBA ,0x8FD9 ,0x9FF8   /* 240 ~ 247 */
     ,0x6E17 ,0x7E36 ,0x4E55 ,0x5E74 ,0x2E93 ,0x3EB2 ,0x0ED1 ,0x1EF0
};
#endif

#if ENABLE_CRC16_XMODEM
extern uint16_t CRC16_xmodem(uint8_t* _buffer, int16_t _start_idx, int16_t _length)
{
    uint16_t crc = 0x0000;
    int16_t ii;

    for (ii = _start_idx; ii < _start_idx + _length; ++ii)
    {
        crc = (TABLE_POLYNOMIAL_CRC16[((crc >> 8) ^ _buffer[ii]) & 0xFF] ^ (crc << 8));
    }
    return crc;
}
#endif

#if ENABLE_CRC16_XMODEM_LONG
extern uint16_t CRC16_xmodemLong(uint8_t* _buffer, uint16_t _start_crc, int32_t _start_idx, int32_t _length)
{
    uint16_t crc = _start_crc;
    int32_t ii;

    for (ii = _start_idx; ii < _start_idx + _length; ++ii)
    {
        crc = (TABLE_POLYNOMIAL_CRC16[((crc >> 8) ^ _buffer[ii]) & 0xFF] ^ (crc << 8));
    }
    return crc;
}
#endif

#if ENABLE_CRC16_CCITT
extern uint16_t CRC16_ccitt(uint8_t* _buffer, int16_t _start_idx, int16_t _length)
{
    uint16_t crc = 0xFFFF;
    int16_t ii;

    for (ii = _start_idx; ii < _start_idx + _length; ++ii)
    {
        crc = (uint16_t)(TABLE_POLYNOMIAL_CRC16[((crc >> 8) ^ _buffer[ii]) & 0xFF] ^ (crc << 8));
    }
    return crc;
}
#endif

#if ENABLE_CRC16_MODBUS
/* ######################################################################### CRC16 - MODBUS */
static uint16_t TABLE_POLYNOMIAL_MODBUS[256] =
{
      0x0000 ,0xC0C1 ,0xC181 ,0x0140 ,0xC301 ,0x03C0 ,0x0280 ,0xC241   /* 000 ~ 007 */
     ,0xC601 ,0x06C0 ,0x0780 ,0xC741 ,0x0500 ,0xC5C1 ,0xC481 ,0x0440   /* 008 ~ 015 */
     ,0xCC01 ,0x0CC0 ,0x0D80 ,0xCD41 ,0x0F00 ,0xCFC1 ,0xCE81 ,0x0E40   /* 016 ~ 023 */
     ,0x0A00 ,0xCAC1 ,0xCB81 ,0x0B40 ,0xC901 ,0x09C0 ,0x0880 ,0xC841   /* 024 ~ 031 */
     ,0xD801 ,0x18C0 ,0x1980 ,0xD941 ,0x1B00 ,0xDBC1 ,0xDA81 ,0x1A40   /* 032 ~ 039 */
     ,0x1E00 ,0xDEC1 ,0xDF81 ,0x1F40 ,0xDD01 ,0x1DC0 ,0x1C80 ,0xDC41   /* 040 ~ 047 */
     ,0x1400 ,0xD4C1 ,0xD581 ,0x1540 ,0xD701 ,0x17C0 ,0x1680 ,0xD641   /* 048 ~ 055 */
     ,0xD201 ,0x12C0 ,0x1380 ,0xD341 ,0x1100 ,0xD1C1 ,0xD081 ,0x1040   /* 056 ~ 063 */
     ,0xF001 ,0x30C0 ,0x3180 ,0xF141 ,0x3300 ,0xF3C1 ,0xF281 ,0x3240   /* 064 ~ 071 */
     ,0x3600 ,0xF6C1 ,0xF781 ,0x3740 ,0xF501 ,0x35C0 ,0x3480 ,0xF441   /* 072 ~ 079 */
     ,0x3C00 ,0xFCC1 ,0xFD81 ,0x3D40 ,0xFF01 ,0x3FC0 ,0x3E80 ,0xFE41   /* 080 ~ 087 */
     ,0xFA01 ,0x3AC0 ,0x3B80 ,0xFB41 ,0x3900 ,0xF9C1 ,0xF881 ,0x3840   /* 088 ~ 095 */
     ,0x2800 ,0xE8C1 ,0xE981 ,0x2940 ,0xEB01 ,0x2BC0 ,0x2A80 ,0xEA41   /* 096 ~ 103 */
     ,0xEE01 ,0x2EC0 ,0x2F80 ,0xEF41 ,0x2D00 ,0xEDC1 ,0xEC81 ,0x2C40   /* 104 ~ 111 */
     ,0xE401 ,0x24C0 ,0x2580 ,0xE541 ,0x2700 ,0xE7C1 ,0xE681 ,0x2640   /* 112 ~ 119 */
     ,0x2200 ,0xE2C1 ,0xE381 ,0x2340 ,0xE101 ,0x21C0 ,0x2080 ,0xE041   /* 120 ~ 127 */
     ,0xA001 ,0x60C0 ,0x6180 ,0xA141 ,0x6300 ,0xA3C1 ,0xA281 ,0x6240   /* 128 ~ 135 */
     ,0x6600 ,0xA6C1 ,0xA781 ,0x6740 ,0xA501 ,0x65C0 ,0x6480 ,0xA441   /* 136 ~ 143 */
     ,0x6C00 ,0xACC1 ,0xAD81 ,0x6D40 ,0xAF01 ,0x6FC0 ,0x6E80 ,0xAE41   /* 144 ~ 151 */
     ,0xAA01 ,0x6AC0 ,0x6B80 ,0xAB41 ,0x6900 ,0xA9C1 ,0xA881 ,0x6840   /* 152 ~ 159 */
     ,0x7800 ,0xB8C1 ,0xB981 ,0x7940 ,0xBB01 ,0x7BC0 ,0x7A80 ,0xBA41   /* 160 ~ 167 */
     ,0xBE01 ,0x7EC0 ,0x7F80 ,0xBF41 ,0x7D00 ,0xBDC1 ,0xBC81 ,0x7C40   /* 168 ~ 175 */
     ,0xB401 ,0x74C0 ,0x7580 ,0xB541 ,0x7700 ,0xB7C1 ,0xB681 ,0x7640   /* 176 ~ 183 */
     ,0x7200 ,0xB2C1 ,0xB381 ,0x7340 ,0xB101 ,0x71C0 ,0x7080 ,0xB041   /* 184 ~ 191 */
     ,0x5000 ,0x90C1 ,0x9181 ,0x5140 ,0x9301 ,0x53C0 ,0x5280 ,0x9241   /* 192 ~ 199 */
     ,0x9601 ,0x56C0 ,0x5780 ,0x9741 ,0x5500 ,0x95C1 ,0x9481 ,0x5440   /* 200 ~ 207 */
     ,0x9C01 ,0x5CC0 ,0x5D80 ,0x9D41 ,0x5F00 ,0x9FC1 ,0x9E81 ,0x5E40   /* 208 ~ 215 */
     ,0x5A00 ,0x9AC1 ,0x9B81 ,0x5B40 ,0x9901 ,0x59C0 ,0x5880 ,0x9841   /* 216 ~ 223 */
     ,0x8801 ,0x48C0 ,0x4980 ,0x8941 ,0x4B00 ,0x8BC1 ,0x8A81 ,0x4A40   /* 224 ~ 231 */
     ,0x4E00 ,0x8EC1 ,0x8F81 ,0x4F40 ,0x8D01 ,0x4DC0 ,0x4C80 ,0x8C41   /* 232 ~ 239 */
     ,0x4400 ,0x84C1 ,0x8581 ,0x4540 ,0x8701 ,0x47C0 ,0x4680 ,0x8641   /* 240 ~ 247 */
     ,0x8201 ,0x42C0 ,0x4380 ,0x8341 ,0x4100 ,0x81C1 ,0x8081 ,0x4040
};
extern uint16_t CRC16_modbus(uint8_t* _buffer, int16_t _start_idx, int16_t _length)
{
    uint16_t crc = 0xFFFF;
    int16_t ii;

    for (ii = _start_idx; ii < _start_idx + _length; ++ii)
    {
        crc = (uint16_t)(TABLE_POLYNOMIAL_MODBUS[(crc ^ _buffer[ii]) & 0xFF] ^ (crc >> 8));
    }

    return crc;
}
#endif

/* ######################################################################### 체크썸 */
#if ENABLE_CRC8_CHECKSUM
extern uint8_t CRC8_checksum(uint8_t* _buffer, int16_t _start_idx, int16_t _length)
{
    uint8_t sum = 0x00;
    int16_t ii;

    for (ii = _start_idx; ii < _start_idx + _length; ++ii)
    {
        sum += _buffer[ii];
    }
    return sum;
}
#endif

#if ENABLE_CRC8_CHECKSUM_NOT
extern uint8_t CRC8_checksumNot(uint8_t* _buffer, int16_t _start_idx, int16_t _length)
{
    uint8_t sum = 0x00;
    int16_t ii;

    for (ii = _start_idx; ii < _start_idx + _length; ++ii)
    {
        sum += _buffer[ii];
    }
    return ~sum;
}
#endif

#if ENABLE_CRC8_CHECKSUM_XOR
extern uint8_t CRC8_checkXOR(uint8_t* _buffer, int16_t _start_idx, int16_t _length)
{
	uint8_t xor = 0x00;
	int16_t ii;

	for (ii = _start_idx; ii < _start_idx + _length; ++ii)
	{
		xor ^= _buffer[ii];
	}
	return xor;
}
#endif

#if ENABLE_CRC8_SHT75
/* ######################################################################### 기타 - SHT75 온습도 센서 */
static uint8_t TABLE_SHT75_XOR[256] =
{
         0,  49,  98,  83, 196, 245, 166, 151   /* 000 ~ 007 */
     , 185, 136, 219, 234, 125,  76,  31,  46   /* 008 ~ 015 */
     ,  67, 114,  33,  16, 135, 182, 229, 212   /* 016 ~ 023 */
     , 250, 203, 152, 169,  62,  15,  92, 109   /* 024 ~ 031 */
     , 134, 183, 228, 213,  66, 115,  32,  17   /* 032 ~ 039 */
     ,  63,  14,  93, 108, 251, 202, 153, 168   /* 040 ~ 047 */
     , 197, 244, 167, 150,   1,  48,  99,  82   /* 048 ~ 055 */
     , 124,  77,  30,  47, 184, 137, 218, 235   /* 056 ~ 063 */
     ,  61,  12,  95, 110, 249, 200, 155, 170   /* 064 ~ 071 */
     , 132, 181, 230, 215,  64, 113,  34,  19   /* 072 ~ 079 */
     , 126,  79,  28,  45, 186, 139, 216, 233   /* 080 ~ 087 */
     , 199, 246, 165, 148,   3,  50,  97,  80   /* 088 ~ 095 */
     , 187, 138, 217, 232, 127,  78,  29,  44   /* 096 ~ 103 */
     ,   2,  51,  96,  81, 198, 247, 164, 149   /* 104 ~ 111 */
     , 248, 201, 154, 171,  60,  13,  94, 111   /* 112 ~ 119 */
     ,  65, 112,  35,  18, 133, 180, 231, 214   /* 120 ~ 127 */
     , 122,  75,  24,  41, 190, 143, 220, 237   /* 128 ~ 135 */
     , 195, 242, 161, 144,   7,  54, 101,  84   /* 136 ~ 143 */
     ,  57,   8,  91, 106, 253, 204, 159, 174   /* 144 ~ 151 */
     , 128, 177, 226, 211,  68, 117,  38,  23   /* 152 ~ 159 */
     , 252, 205, 158, 175,  56,   9,  90, 107   /* 160 ~ 167 */
     ,  69, 116,  39,  22, 129, 176, 227, 210   /* 168 ~ 175 */
     , 191, 142, 221, 236, 123,  74,  25,  40   /* 176 ~ 183 */
     ,   6,  55, 100,  85, 194, 243, 160, 145   /* 184 ~ 191 */
     ,  71, 118,  37,  20, 131, 178, 225, 208   /* 192 ~ 199 */
     , 254, 207, 156, 173,  58,  11,  88, 105   /* 200 ~ 207 */
     ,   4,  53, 102,  87, 192, 241, 162, 147   /* 208 ~ 215 */
     , 189, 140, 223, 238, 121,  72,  27,  42   /* 216 ~ 223 */
     , 193, 240, 163, 146,   5,  52, 103,  86   /* 224 ~ 231 */
     , 120,  73,  26,  43, 188, 141, 222, 239   /* 232 ~ 239 */
     , 130, 179, 224, 209,  70, 119,  36,  21   /* 240 ~ 247 */
     ,  59,  10,  89, 104, 255, 206, 157, 172
};
extern uint8_t CRC8_sht75(uint8_t _cmd, uint8_t* _buffer, int16_t _start_idx, int16_t _length)
{
    uint8_t crc = _cmd;
    int16_t ii;

    for (ii = _start_idx; ii < _start_idx + _length; ++ii)
    {
        crc = TABLE_SHT75_XOR[ crc ] ^ _buffer[ii];
    }

    crc = TABLE_SHT75_XOR[ crc ];
    return    ((crc & 0x01) << 7)
            | ((crc & 0x02) << 5)
            | ((crc & 0x04) << 3)
            | ((crc & 0x08) << 1)
            | ((crc & 0x10) >> 1)
            | ((crc & 0x20) >> 3)
            | ((crc & 0x40) >> 5)
            | ((crc & 0x80) >> 7);
}
#endif
