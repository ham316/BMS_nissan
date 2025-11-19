#include "SpiUser.h"
#include "Gpio.h"
/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
//##### SPI 관련
static Lpspi_Ip_ExternalDeviceType*     g_pSpi_0;

//##### SPI 관련
static Lpspi_Ip_ExternalDeviceType*     g_pSpi_2;

//##### SPI 관련
static Lpspi_Ip_ExternalDeviceType*     g_pSpi_1;

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */




//#############################################################
extern boolean Spi0_Init(const Lpspi_Ip_ExternalDeviceType* _ptype)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		singletone = true;
		g_pSpi_0   = (Lpspi_Ip_ExternalDeviceType*)_ptype;
	}

	return true;
}
static void Spi0_RemoveClear(void)
{
	uint16 tx_data[3] = {0x0, 0x0, 0x0};
	uint16 rx_data[3] = {0x0, 0x0, 0x0};
	Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);
}
extern void Spi0_WriteReg(uint16 _regAddrVal)
{
	Lpspi_Ip_StatusType status = LPSPI_IP_STATUS_SUCCESS;
	uint16 tx_data[3] = {0x0, 0x0, 0x0};
	uint16 rx_data[3] = {0x0, 0x0, 0x0};
	tx_data[0] = _regAddrVal;

	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);
	Spi0_RemoveClear();
	if( status != LPSPI_IP_STATUS_SUCCESS )
	{
		dprint("%s", "ERROR");
	}
}
extern uint16 Spi0_ReceiveReg(uint16 _regAddr)
{
	//F0(48) -------- F1(48) --------- F2(48) ---------- F3
	Lpspi_Ip_StatusType status = LPSPI_IP_STATUS_SUCCESS;
	uint16 tx_data[3]   = {0x0, 0x0, 0x0};
	uint16 rx_data[3]   = {0x0, 0x0, 0x0};

	//F0
	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);

	//F1 - 제어 명령
	tx_data[0] = _regAddr;
	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);

	//F2 - 수신
	memset(rx_data, 0x00, sizeof(rx_data));
	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);
	Spi0_RemoveClear();
	if( status != LPSPI_IP_STATUS_SUCCESS )
	{
		dprint("%s", "ERROR");
	}
	return rx_data[0];
}

extern uint16 Spi0_ReceiveReg2(uint8* _regAddr)
{
	//F0(48) -------- F1(48) --------- F2(48) ---------- F3
	Lpspi_Ip_StatusType status = LPSPI_IP_STATUS_SUCCESS;
	uint8 tx_data[4]   = {0x0, 0x0, 0x0, 0x0};
	uint8 rx_data[4]   = {0x0, 0x0, 0x0, 0x0};
	uint16 return_data = 0x0000;

	//F0
	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);

	//F1 - 제어 명령
	tx_data[0] = _regAddr[0];
	tx_data[4] = _regAddr[4];
	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);

	//F2 - 수신
	memset(rx_data, 0x00, sizeof(rx_data));
	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)rx_data, (uint16)sizeof(rx_data), (uint32)SPI_SEND_TIMEOUT);
	Spi0_RemoveClear();
	if( status != LPSPI_IP_STATUS_SUCCESS )
	{
		dprint("%s", "ERROR");
	}
	return_data = rx_data[1]<<8;
	return_data = return_data + rx_data[2];
	return return_data;
}

extern boolean Spi0_ReceiveData(uint16* _pdst)  //_pdst - 3크기 배열
{
	//16bit convert-------- dataA(16) --------- dataB(16)
	Lpspi_Ip_StatusType status = LPSPI_IP_STATUS_SUCCESS;
	uint16 tx_data[3] = {0x0, 0x0, 0x0};

	status = Lpspi_Ip_SyncTransmit(g_pSpi_0, (uint8*)tx_data, (uint8*)_pdst, (uint16)sizeof(tx_data), (uint32)SPI_SEND_TIMEOUT);

	if( status != LPSPI_IP_STATUS_SUCCESS )
	{
		dprint("%s", "ERROR");
		return false;
	}
	return true;
}

//#############################################################
extern boolean Spi2_Init(const Lpspi_Ip_ExternalDeviceType* _ptype)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		singletone = true;
		g_pSpi_2   = (Lpspi_Ip_ExternalDeviceType*)_ptype;
	}

	return true;
}
extern void Spi2_Send(uint16 _data)
{
	uint8 rx_buffer[2];
	Lpspi_Ip_SyncTransmit(g_pSpi_2, (uint8*)(&_data), rx_buffer, (uint16)sizeof(rx_buffer), (uint32)SPI_SEND_TIMEOUT);
}

//#############################################################
extern boolean Spi1_Init(const Lpspi_Ip_ExternalDeviceType* _ptype)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		singletone = true;
		g_pSpi_1   = (Lpspi_Ip_ExternalDeviceType*)_ptype;
	}

	return true;
}

extern bool Spi1_Send(uint8* _tx_buffer, uint8* _rx_buffer)
{
	Lpspi_Ip_StatusType status = LPSPI_IP_STATUS_SUCCESS;
	uint8 tx[8];
	uint8 rx[8];
	memset(tx, 0x00, 8);
	memset(rx, 0x00, 8);
	memcpy(tx, _tx_buffer, 8);

	Gpio_BmicCS(0);
	status = Lpspi_Ip_SyncTransmit(g_pSpi_1, tx, rx, 8, (uint32)SPI_SEND_TIMEOUT);
	Gpio_BmicCS(1);


	memcpy(_rx_buffer, rx, 8);

	if( status != LPSPI_IP_STATUS_SUCCESS )
	{
		return false;
	}
	return true;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Sbc_Ip_SpiTransferExternal
 * Description   : SPI access for external devices
 *
 *END**************************************************************************/
boolean Sbc_Ip_SpiTransferExternal(const uint8 * pTxBuffer, uint8 * pRxBuffer)
{
//    Std_ReturnType eStatus = E_OK;

//#ifdef USE_IPV_DSPI
//    const Spi_Ip_ExternalDeviceType *ExternalDevice = pSpiSetup->Extension;
//    (void)pSpiSetup->Spi; /* Unused parameter. */
//#elif defined(USE_IPV_LPSPI)
//    const Lpspi_Ip_ExternalDeviceType *ExternalDevice = pSpiSetup->Extension;
//    (void)pSpiSetup->Spi; /* Unused parameter. */
//#else
//    const Spi_DataBufferType *spiDataToSend = (const Spi_DataBufferType *)pTxBuffer;
//    Spi_DataBufferType       *spiReceivedData = (Spi_DataBufferType *)pRxBuffer;
//    const Spi_SequenceType   *SpiSequence = pSpiSetup->Extension;
//#if (2U != SBC_FS26_SPI_LEVEL_DELIVERED)
//    (void)pSpiSetup->SyncTransmit;  /* Unused parameter. */
//    (void)pSpiSetup->Timeout;  /* Unused parameter. */
//#endif /* (2U != SBC_FS26_SPI_LEVEL_DELIVERED) */
//#endif

    /* Start SPI transfer */
//#ifdef USE_IPV_DSPI
//    if (FALSE == pSpiSetup->SyncTransmit)
//    {
//        s_transferStatus = E_NOT_OK;
//        eStatus = (Std_ReturnType)Spi_Ip_AsyncTransmit(ExternalDevice,
//                                                     (uint8 *)pTxBuffer,
//                                                     (uint8 *)pRxBuffer,
//                                                     (uint16)pSpiSetup->NumberOfBytes,
//                                                     (Spi_Ip_CallbackType)Sbc_Ip_SpiNotifyTransferEnd);
//        eStatus |= (Std_ReturnType)Sbc_Ip_WaitForAsyncTransmitEnd(pSpiSetup->Timeout);
//    }
//    else
//    {
//        eStatus = (Std_ReturnType)Spi_Ip_SyncTransmit(ExternalDevice,
//                                                    (uint8 *)pTxBuffer,
//                                                    (uint8 *)pRxBuffer,
//                                                    (uint16)pSpiSetup->NumberOfBytes,
//                                                    pSpiSetup->Timeout);
//    }
//#elif defined(USE_IPV_LPSPI)
//    if (FALSE == pSpiSetup->SyncTransmit)
//    {
//        s_transferStatus = E_NOT_OK;
//        eStatus = (Std_ReturnType)Lpspi_Ip_AsyncTransmit(ExternalDevice,
//                                                       (uint8 *)pTxBuffer,
//                                                       (uint8 *)pRxBuffer,
//                                                       (uint16)pSpiSetup->NumberOfBytes,
//                                                       (Lpspi_Ip_CallbackType)Sbc_Ip_SpiNotifyTransferEnd);
//        eStatus |= (Std_ReturnType)Sbc_Ip_WaitForAsyncTransmitEnd(pSpiSetup->Timeout);
//    }
//    else
//    {
//        eStatus = (Std_ReturnType)Lpspi_Ip_SyncTransmit(ExternalDevice,
//                                                      (uint8 *)pTxBuffer,
//                                                      (uint8 *)pRxBuffer,
//                                                      (uint16)pSpiSetup->NumberOfBytes,
//                                                      pSpiSetup->Timeout);
	// 230621
		Lpspi_Ip_StatusType status = LPSPI_IP_STATUS_SUCCESS;

		Gpio_SbcCS(0);
		status = (Std_ReturnType)Lpspi_Ip_SyncTransmit(g_pSpi_0,
                                                      (uint8 *)pTxBuffer,
                                                      (uint8 *)pRxBuffer,
                                                      (uint16)((uint8)(0x04U)),
        											  (uint32)SPI_SEND_TIMEOUT);
		if( status != LPSPI_IP_STATUS_SUCCESS )
		{
			return E_NOT_OK;
		}
		Gpio_SbcCS(1);

		return E_OK;
//    }
//#else
//    eStatus = (Std_ReturnType)Spi_SetupEB((Spi_ChannelType) pSpiSetup->Spi, spiDataToSend, spiReceivedData, (Spi_NumberOfDataType)pSpiSetup->NumberOfBytes);
//
//    if ((Std_ReturnType)E_OK == eStatus)
//    {
//#if (2U == SBC_FS26_SPI_LEVEL_DELIVERED)
//        if (FALSE == pSpiSetup->SyncTransmit)
//        {
//#endif /* (2U == SBC_FS26_SPI_LEVEL_DELIVERED) */
//            s_transferStatus = E_NOT_OK;
//#if ((2U == SBC_FS26_SPI_LEVEL_DELIVERED) || (1U == SBC_FS26_SPI_LEVEL_DELIVERED))
//            eStatus |= (Std_ReturnType)Spi_AsyncTransmit(*SpiSequence);
//            eStatus |= (Std_ReturnType)Sbc_Ip_WaitForAsyncTransmitEnd(pSpiSetup->Timeout);
//#endif /* ((2U == SBC_FS26_SPI_LEVEL_DELIVERED) || (1U == SBC_FS26_SPI_LEVEL_DELIVERED)) */
//#if (2U == SBC_FS26_SPI_LEVEL_DELIVERED)
//        }
//        else
//        {
//#endif /* (2U == SBC_FS26_SPI_LEVEL_DELIVERED) */
//#if ((2U == SBC_FS26_SPI_LEVEL_DELIVERED) || (0U == SBC_FS26_SPI_LEVEL_DELIVERED))
//            eStatus |= (Std_ReturnType)Spi_SyncTransmit(*SpiSequence);
//#endif /* ((2U == SBC_FS26_SPI_LEVEL_DELIVERED) || (0U == SBC_FS26_SPI_LEVEL_DELIVERED)) */
//#if (2U == SBC_FS26_SPI_LEVEL_DELIVERED)
//        }
//#endif /* (2U == SBC_FS26_SPI_LEVEL_DELIVERED) */
//    }
//#endif

//    (void)s_transferStatus;

//    return eStatus;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_SPI(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "# Spi2> 1: 0x0000  2: 0xFFFF 3: 0x0001 4: 0x8000           \r\n");
                mprint("%s", "# \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
            } break;

            //#####
            case '1':
            	Spi2_Send(0x0000);
            	Spi2_Send(0x0001);
            	Spi2_Send(0x0002);
            	Spi2_Send(0x0004);
            	Spi2_Send(0x0008);
            	break;
            case '2': Spi2_Send(0xFFFF); break;
            case '3': Spi2_Send(0x0001); break;
            case '4': Spi2_Send(0x8000); break;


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
