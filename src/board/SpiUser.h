/**
 * @file       Spi.h
 * @brief      SPI 처리
 * @author     HDC
 * @note
 *             Lpspi_Ip_ExternalDeviceType 의 instance 설정에 버그 있는듯 하다. GUI 설정 후 수동 변경 필요 (SPI 번호로)
 * @date       2023.04.27 최초
 * @change
 */
#pragma once
#include "../_global.h"
#include "Lpspi_Ip.h"
#include "StandardTypes.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define SPI_SEND_TIMEOUT   (168000 * 100)   //168000 = 약 1ms

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern boolean Spi0_Init(const Lpspi_Ip_ExternalDeviceType* _ptype);
extern void Spi0_WriteReg(uint16 _regAddrVal);
extern uint16 Spi0_ReceiveReg(uint16 _regAddr);
extern uint16 Spi0_ReceiveReg2(uint8* _regAddr);
extern boolean Spi0_ReceiveData(uint16* _pdst);

//#############################################################
extern boolean Spi2_Init(const Lpspi_Ip_ExternalDeviceType* _ptype);
extern void Spi2_Send(uint16 _data);

//#############################################################
extern boolean Spi1_Init(const Lpspi_Ip_ExternalDeviceType* _ptype);
extern boolean Spi1_Send(uint8* _tx_buffer, uint8* _rx_buffer);
/*!
 * @brief SPI transfer.
 *
 * This function transfers data via SPI.
 *
 * @param[in] pSpiSetup      SPI interface setup
 * @param[in] pTxBuffer      SPI Tx buffer
 * @param[out] pRxBuffer     SPI Rx buffer
 */
extern boolean Sbc_Ip_SpiTransferExternal(const uint8 * pTxBuffer, uint8 * pRxBuffer);

//#############################################################
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_SPI(void);
#endif


