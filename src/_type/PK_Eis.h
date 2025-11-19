/**
 * @file       PK_Eis.h
 * @brief      EIS 타입
 * @author     HDC
 * @note
 * @date       2023.01.12
 * @change
 *             
*/
#pragma once

#pragma pack(push, 1)
typedef struct _PK_EIS_A0t
{
	/* #CAN - 0x17FFA001 - 전체 전송 */
	uint8_t  TestCurrent;
	uint8_t  TestVoltage;
	uint8_t  Decade;
	uint8_t  Freqeuncy;
	uint8_t  Delay;
	uint8_t  SingleFreqeuncy_H;
	uint8_t  SingleFreqeuncy_L;
	uint8_t  __reserved_1[1];
	/* #CAN - 0x17FFA002 - 전체 전송 */
	int16_t  InductorValue;
	uint8_t  __reserved_2[6];
}PK_EIS_A0t;

typedef struct _PK_EIS_A1t
{
	/* #CAN - 0x170xA101 */
	uint8_t  FreqeuncyCount;
	uint8_t  __reserved[7];
}PK_EIS_A1t;

typedef struct _PK_EIS_A2t
{
	/* #CAN - 0x170xA201 */
	float    Freqeuncy;
	float    R;
	/* #CAN - 0x170xA202 */
	double   Real_Z;
	/* #CAN - 0x170xA203 */
	double   Img_Z;
	/* #CAN - 0x170xA204 */
	float    T;
	float    Temperature;
	/* #CAN - 0x170xA205 */
	float    VDC;
	uint8_t  status;
	uint8_t  __reserved[3];
}PK_EIS_A2t;
#pragma pack(pop)
