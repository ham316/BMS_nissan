#include "FS26.h"
#include "SchM_Sbc_fs26.h"
/* ------------------------------------------------------------------------ 占쎌읈占쎈열, 占쎄땀�겫占� 癰귨옙占쎈땾 獄쏉옙 占쎌젟占쎌벥 (Global variable) */

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/**
* @brief Command type.
*/
typedef enum
{
    SBC_FS26_COM_READ, /**< Register Read */
    SBC_FS26_COM_WRITE /**< Register Write */
} Sbc_fs26_CommandType;

/**
* @brief Structure representing transmit data frame.
*
*/
typedef struct
{
    /** @brief Main/Fail Safe register selection. */
    boolean bIsFailSafe;
    /** @brief Register address. */
    uint8 u8RegisterAddress;
    /** @brief Command type (R/W). */
    Sbc_fs26_CommandType commandType;
    /** @brief Data to be written to the register.
    *   If commandType is "read", this value will be ignored. */
    uint16 u16WriteData;
} Sbc_fs26_TxFrameType;


struct SBC_Control SBC_Control_temp;
/**
* @brief Structure representing Sbc device's state.
*/
typedef enum
{
    FS_STATES_DEBUG_ENTRY  = 0x00U, /**< Sbc is currently in DEBUG ENTRY phase */
    FS_STATES_MONITORING   = 0x01U, /**< Sbc is currently in ENABLE MONITORING phase */
    FS_STATES_RSTB_RELEASE = 0x02U, /**< Sbc is currently in RSTB RELEASE phase */
    FS_STATES_INIT_FS      = 0x03U, /**< Sbc is currently in FS_INIT phase */
    FS_STATES_FS0B_ASSERT  = 0x04U, /**< Sbc is currently in FS0B NOT RELEASED phase */
    FS_STATES_NORMAL_FS    = 0x05U, /**< Sbc is currently in NORMAL_FS phase */
    FS_STATES_INVALID      = 0x06U  /**< Sbc did not respond or an error occured */
} Sbc_fs26_DeviceState;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
/* Data frame macros. */
/**
* @brief Length of the communication frame.
*/

#define SBC_FS26_COMM_FRAME_SIZE  ((uint8)(0x04U))

/**
* @brief SPI register address shift.
*/
#define SBC_FS26_REG_ADDR_SHIFT   ((uint8)(0x01U))

/**
* @brief Command type field mask.
*/
#define SBC_FS26_CMD_TYPE_MASK    ((uint8)(0x01U))
/* CRC macros used for SPI communication. */
/**
* @brief Size of CRC table.
*/
#define SBC_FS26_CRC_TBL_SIZE     ((uint16)(256U))
/**
* @brief CRC initial value.
*/
#define SBC_FS26_COM_CRC_INIT     ((uint8)(0xFFU))

/**
* @brief Time wait to check Abist 2 done.
*/
#define SBC_FS26_WAIT_ABIST2      ((uint16)(10000U))

/**
* @brief Time wait device to Init FS state.
*/
#define SBC_FS26_WAIT_INITFS      ((uint16)(10000U))

/**
* @brief Maximum register address.
*/
#define SBC_FS26_MAX_REG_ADD      ((uint8)(0x3CU))

/**
* @brief MISO general device status bits mask.
*/
#define SBC_FS26_DEVICE_STATUS_MASK_U8  ((uint8)(0x37U))

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
#define SBC_FS26_START_SEC_CONST_8
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"

/**
* @brief CRC lookup table.
*/
static const uint8 au8CrcTable[SBC_FS26_CRC_TBL_SIZE] = {
    0x00U, 0x1DU, 0x3AU, 0x27U, 0x74U, 0x69U, 0x4EU, 0x53U, 0xE8U, 0xF5U, 0xD2U, 0xCFU, 0x9CU,
    0x81U, 0xA6U, 0xBBU, 0xCDU, 0xD0U, 0xF7U, 0xEAU, 0xB9U, 0xA4U, 0x83U, 0x9EU, 0x25U, 0x38U,
    0x1FU, 0x02U, 0x51U, 0x4CU, 0x6BU, 0x76U, 0x87U, 0x9AU, 0xBDU, 0xA0U, 0xF3U, 0xEEU, 0xC9U,
    0xD4U, 0x6FU, 0x72U, 0x55U, 0x48U, 0x1BU, 0x06U, 0x21U, 0x3CU, 0x4AU, 0x57U, 0x70U, 0x6DU,
    0x3EU, 0x23U, 0x04U, 0x19U, 0xA2U, 0xBFU, 0x98U, 0x85U, 0xD6U, 0xCBU, 0xECU, 0xF1U, 0x13U,
    0x0EU, 0x29U, 0x34U, 0x67U, 0x7AU, 0x5DU, 0x40U, 0xFBU, 0xE6U, 0xC1U, 0xDCU, 0x8FU, 0x92U,
    0xB5U, 0xA8U, 0xDEU, 0xC3U, 0xE4U, 0xF9U, 0xAAU, 0xB7U, 0x90U, 0x8DU, 0x36U, 0x2BU, 0x0CU,
    0x11U, 0x42U, 0x5FU, 0x78U, 0x65U, 0x94U, 0x89U, 0xAEU, 0xB3U, 0xE0U, 0xFDU, 0xDAU, 0xC7U,
    0x7CU, 0x61U, 0x46U, 0x5BU, 0x08U, 0x15U, 0x32U, 0x2FU, 0x59U, 0x44U, 0x63U, 0x7EU, 0x2DU,
    0x30U, 0x17U, 0x0AU, 0xB1U, 0xACU, 0x8BU, 0x96U, 0xC5U, 0xD8U, 0xFFU, 0xE2U, 0x26U, 0x3BU,
    0x1CU, 0x01U, 0x52U, 0x4FU, 0x68U, 0x75U, 0xCEU, 0xD3U, 0xF4U, 0xE9U, 0xBAU, 0xA7U, 0x80U,
    0x9DU, 0xEBU, 0xF6U, 0xD1U, 0xCCU, 0x9FU, 0x82U, 0xA5U, 0xB8U, 0x03U, 0x1EU, 0x39U, 0x24U,
    0x77U, 0x6AU, 0x4DU, 0x50U, 0xA1U, 0xBCU, 0x9BU, 0x86U, 0xD5U, 0xC8U, 0xEFU, 0xF2U, 0x49U,
    0x54U, 0x73U, 0x6EU, 0x3DU, 0x20U, 0x07U, 0x1AU, 0x6CU, 0x71U, 0x56U, 0x4BU, 0x18U, 0x05U,
    0x22U, 0x3FU, 0x84U, 0x99U, 0xBEU, 0xA3U, 0xF0U, 0xEDU, 0xCAU, 0xD7U, 0x35U, 0x28U, 0x0FU,
    0x12U, 0x41U, 0x5CU, 0x7BU, 0x66U, 0xDDU, 0xC0U, 0xE7U, 0xFAU, 0xA9U, 0xB4U, 0x93U, 0x8EU,
    0xF8U, 0xE5U, 0xC2U, 0xDFU, 0x8CU, 0x91U, 0xB6U, 0xABU, 0x10U, 0x0DU, 0x2AU, 0x37U, 0x64U,
    0x79U, 0x5EU, 0x43U, 0xB2U, 0xAFU, 0x88U, 0x95U, 0xC6U, 0xDBU, 0xFCU, 0xE1U, 0x5AU, 0x47U,
    0x60U, 0x7DU, 0x2EU, 0x33U, 0x14U, 0x09U, 0x7FU, 0x62U, 0x45U, 0x58U, 0x0BU, 0x16U, 0x31U,
    0x2CU, 0x97U, 0x8AU, 0xADU, 0xB0U, 0xE3U, 0xFEU, 0xD9U, 0xC4U
};

#define SBC_FS26_STOP_SEC_CONST_8
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"
/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#define SBC_FS26_START_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"

/**
* @brief Local copy of the pointer to the configuration data.
*/
static const Sbc_fs26_ConfigType* Sbc_fs26_pConfigPtr;

#define SBC_FS26_STOP_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"

#define SBC_FS26_START_SEC_VAR_CLEARED_BOOLEAN
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"
/**
* @brief Initialization flag, FALSE = Sbc_fs26_Init function was not called yet.
*/
static boolean bIsInitialized;

/**
* @brief Allow or prevent watchdog trigger.
*/
static boolean bGateWdgTrigger;

/**
* @brief Indicate watchdog trigger in progress or not.
*/
static boolean bIsWdgTrigger;

#define SBC_FS26_STOP_SEC_VAR_CLEARED_BOOLEAN
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"

#define  SBC_FS26_START_SEC_VAR_CLEARED_16
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"
/**
* @brief Global copy of the wdg token.
*/
static uint16 u16WdwToken;

#define SBC_FS26_STOP_SEC_VAR_CLEARED_16
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"

/* ------------------------------------------------------------------------ 占쎈맙占쎈땾 占쎌젟占쎌벥 (static, extern 占쎄문占쎌셽占쎈릭筌욑옙 筌띾Þ苡�) */

#define SBC_FS26_START_SEC_CODE
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"

/**
* @brief        This function calculates CRC value of passed data array.
*               Takes bytes in inverted order due to frame format.
*
* @param[in]    pu8Data         Data array.
* @param[in]    u8DataLen       Length of the data array.
*
* @return       uint8           Result of CRC calculation.
*/
static uint8 Sbc_fs26_CalcCrc(const uint8* pu8Data,
                              uint8 u8DataLen);

/**
* @brief        Performs CRC check of the data array.
*               CRC is expected in the first array item (index 0).
*
* @param[in]    pu8Data         Data array.
* @param[in]    u8DataLen       Length of the data array.
*
* @return       Std_ReturnType  Return code.
*/
static Std_ReturnType Sbc_fs26_CheckCrc(const uint8* pu8Data,
                                        uint8 u8DataLen);

/**
* @brief        Creates a raw frame for SPI transfer.
*
* @param[in]    pTxData          TX data.
* @param[out]   pu8TxFrame       TX frame for SPI transfer.
*
* @return       void
*/
static void Sbc_fs26_CreateSendFrame(const Sbc_fs26_TxFrameType* pTxData,
                                     uint8* pu8TxFrame);

/**
* @brief        Performs SPI transfer.
*
* @param[in]    pTxData          TX data.
* @param[out]   pRxData          RX data. Can be NULL_PTR in case of write-only command.
*
* @return       Std_ReturnType  Return code.
*/
static Std_ReturnType Sbc_fs26_TransferData(const Sbc_fs26_TxFrameType* pTxData,
                                            Sbc_fs26_RxFrameType* pRxData);

/**
* @brief        Performs a write to a single FS26 FS init register (during the INIT_FS phase only).
*
* @param[in]    u8Address          Register address.
* @param[in]    u16WriteData       Register write value.
*
* @return       Std_ReturnType  Return code.
*/
static Std_ReturnType Sbc_fs26_WriteRegisterInit(uint8 u8Address,
                                                 uint16 u16WriteData);

/**
* @brief        Computes Challenger Watchdog answer.
*
* @param[in]    u16Token           Challenge token.
*
* @return       uint16          Result of calculation.
*/

#if (STD_OFF == SBC_FS26_DISABLE_WDG_TIMER)
/**
* @brief        Computes Challenger Watchdog answer.
*
* @param[in]    u16Token           Challenge token.
*
* @return       uint16          Result of calculation.
*/

static uint16 Sbc_fs26_WdComputeAnswer(uint16 u16Token);

/**
* @brief        Check if watchdog refresh was successful.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_CheckWdgRefresh(void);
#endif /*(STD_OFF == SBC_FS26_DISABLE_WDG_TIMER)*/
/**
* @brief        The procedure to compute the RELEASE_FS0B_FS1B [15:0] value to release the safety outputs
*
* @param[in]    eFsOutput       FS output to release.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_ComputeReleaseFsxbValue(Sbc_fs26_FsOutputType eFsOutput);

#if (STD_ON == SBC_FS26_WAKEUP_API)
/**
* @brief        Create wake up source payload for configuring wake up from low-power mode
*
* @param[in]    xWakeupSrc      Wake up source configuration
*
* @return       uint16          Return payload
*/
static uint16 Sbc_fs26_CreateWakeupSrcPayload(Sbc_fs26_WuSrcType xWakeupSrc);

/**
* @brief        Create wake up polarity payload for configuring wake up from low-power mode
*
* @param[in]    xWakeupPol       Wake up polarity configuration.
*
* @return       uint16           Return payload
*/
static uint16 Sbc_fs26_CreateWakeupPolPayload(Sbc_fs26_WuPolType xWakeupPol);
#endif /* (STD_ON == SBC_FS26_WAKEUP_API) */

#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
/**
* @brief        Check parameters for set LDT function.
*
* @param[in]    eLdtFunction      LDT function.
* @param[in]    eLdtMode          LDT mode.
* @param[in]    eLdtLp            LDT low power.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_CheckParametersSetLDT(Sbc_fs26_LdtFuncType eLdtFunction,
                                                     Sbc_fs26_LdtModeType eLdtMode,
                                                     Sbc_fs26_LdtLpType eLdtLp);
#endif /* (STD_ON == SBC_FS26_LDT_FUNCTION_API) */

/**
* @brief        Check parameter for set FsxbRelease.
*
* @param[in]    eFsOutput      Fs release output option.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_CheckParameterFsxbRelease(Sbc_fs26_FsOutputType eFsOutput);

/**
* @brief        Check LBIST and ABIST1 pass.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_CheckLBistABist1(void);

/**
* @brief        Check Register and Otp Error
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_CheckRegAndOTPCorrupt(void);

/**
* @brief        Initialize SBC register
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_InitFSConfigure(void);

/**
* @brief        Check mandatory conditions and initialize register
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_DoInitRegister(void);
#if (STD_ON == SBC_FS26_EXIT_DBG_MODE_ENABLED)
/**
* @brief        Leave debug mode state
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_ExitDebugMode(void);

#endif /*STD_ON == SBC_FS26_EXIT_DBG_MODE_ENABLED*/
/**
* @brief        Time wait need to clear fault error counter
*
* @param[in]    u32TimeValueUs            Time wait.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_TimeWaitClearFault(const uint32 u32TimeValueUs);
/**
* @brief        Decrease fault error counter to zero
*
* @param[in]    u8FaultErrorValue         Number of fault error counter.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_ClearFaultErrorCounter(const uint8 u8FaultErrorValue);
//static Std_ReturnType Sbc_fs26_ClearFaultErrorCounter(void);

#if (STD_ON == SBC_FS26_ABIST2_CHECK_API)
/**
* @brief        Wait for Abist 2 check done and check pass then
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_WaitAbist2DoneAndPass(void);
#endif /* (STD_ON == SBC_FS26_ABIST2_CHECK_API) */

#if (STD_OFF == SBC_FS26_DISABLE_WDG_TIMER)
/**
* @brief        Implement Watchdog trigger process
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_DoWatchdogTriggerProcess(void);
#endif /*(STD_OFF == SBC_FS26_DISABLE_WDG_TIMER)*/
/**
* @brief        Check state and switch device to Init FS state
*
* @param[in]    u16DeviceFSState         Current State of Fail Safe state machine.
*
* @return       Std_ReturnType  Return code
*/
static Std_ReturnType Sbc_fs26_CheckStateAndGotoInitFS(const uint16 u16DeviceFSState);


/* This function calculates CRC value of passed data array. */
static uint8 Sbc_fs26_CalcCrc(const uint8* pu8Data,
                              uint8 u8DataLen)
{
    uint8 u8Crc = SBC_FS26_COM_CRC_INIT;      /* Result. */
    uint8 u8TableIdx = 0U; /* Index to the CRC table. */
    uint8 u8DataIdx = 0U;  /* Index to the data array (memory). */

    if (u8DataLen >= 1U)
    {
        /* Calculate CRC. */
        for (u8DataIdx = 0U; u8DataIdx < (u8DataLen - 1U); u8DataIdx++)
        {
            u8TableIdx = u8Crc ^ pu8Data[u8DataIdx];
            u8Crc = au8CrcTable[u8TableIdx];
        }
    }

    return u8Crc;
}

/* Performs CRC check of the data array. */
static Std_ReturnType Sbc_fs26_CheckCrc(const uint8* pu8Data,
                                        uint8 u8DataLen)
{
    uint8 u8FrameCrc = pu8Data[3]; /* CRC value from resp. */
    uint8 u8CompCrc = 0U;  /* Computed CRC value. */

    /* Check CRC. */
    u8CompCrc = Sbc_fs26_CalcCrc(pu8Data, u8DataLen);

    return (u8CompCrc != u8FrameCrc) ? (Std_ReturnType)E_NOT_OK : (Std_ReturnType)E_OK;
}

/* Creates a raw frame for SPI transfer. */
static void Sbc_fs26_CreateSendFrame(const Sbc_fs26_TxFrameType* pTxData,
                                     uint8* pu8TxFrame)
{
    /* Selects register set (main x fail-safe). */
    pu8TxFrame[0] |= pTxData->bIsFailSafe ? 0x80U : 0x00U;
    /* Sets address of the register. */
    pu8TxFrame[0] |= pTxData->u8RegisterAddress << SBC_FS26_REG_ADDR_SHIFT;

    /* check if register is r or w */
    if (SBC_FS26_COM_READ == pTxData->commandType)
    {
        /* Creates read command. */
        pu8TxFrame[0] &= ~SBC_FS26_CMD_TYPE_MASK;
        /* No data to be sent. */
        pu8TxFrame[1] = 0x00;
        pu8TxFrame[2] = 0x00;
    }
    else
    {
        /* Creates write command. */
        pu8TxFrame[0] |= SBC_FS26_CMD_TYPE_MASK;
        /* Sets data - MSB first. */
        pu8TxFrame[1] = (uint8)(pTxData->u16WriteData >> 8);
        pu8TxFrame[2] = (uint8)(pTxData->u16WriteData);
    }

    /* Sets CRC. */
    pu8TxFrame[3] = Sbc_fs26_CalcCrc(pu8TxFrame, SBC_FS26_COMM_FRAME_SIZE);
}

/* Performs SPI transfer. */
static Std_ReturnType Sbc_fs26_TransferData(const Sbc_fs26_TxFrameType* pTxData,
                                            Sbc_fs26_RxFrameType* pRxData)
{
    uint8 au8SpiTxFrame[SBC_FS26_COMM_FRAME_SIZE] = {0};
    uint8 au8SpiRxFrame[SBC_FS26_COMM_FRAME_SIZE] = {0};
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */
    Sbc_Ip_SpiSetupType spiSetup = {0};

    /* Create the SPI tx frame */
    Sbc_fs26_CreateSendFrame(pTxData, au8SpiTxFrame);

    /* Set spiSetup param */
    spiSetup.Spi = Sbc_fs26_pConfigPtr->pcSpi->u32Spi;
    spiSetup.SyncTransmit = TRUE;
    spiSetup.Extension = Sbc_fs26_pConfigPtr->pcSpi->ext;
    spiSetup.NumberOfBytes =  SBC_FS26_COMM_FRAME_SIZE;
    spiSetup.Timeout = 10000U;

    /* Trigger the SPI transfer */
    eReturnValue = Sbc_Ip_SpiTransferExternal(&au8SpiTxFrame[0], &au8SpiRxFrame[0]);

    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        /* Check the CRC of the retrieved frame */
        eReturnValue = Sbc_fs26_CheckCrc(au8SpiRxFrame, SBC_FS26_COMM_FRAME_SIZE);

        if (((Std_ReturnType)E_OK == eReturnValue) && (NULL_PTR != pRxData))
        {
            /* Copy the retrieved data into the user provided buffer */
            pRxData->u8DeviceStatus = au8SpiRxFrame[0];
            pRxData->u16ReadData = ((uint16)au8SpiRxFrame[1] << 8U) | (uint16)au8SpiRxFrame[2];
        }
    }

    return eReturnValue;
}

/* Performs a write to a single FS26 FS init register (during the INIT_FS phase only). */
static Std_ReturnType Sbc_fs26_WriteRegisterInit(uint8 u8Address,
                                                 uint16 u16WriteData)
{
    uint16 u16WriteDataInv = 0U;             /* Inverted register data. */
    uint8 u8AddressNot = 0U;                 /* Address of _NOT_ register. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    /* Enter critical section. */
    SchM_Enter_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_01();
    eReturnValue = Sbc_fs26_WriteRegister(TRUE, u8Address, u16WriteData);

    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        /* _NOT_ registers have address +1 from normal register. */
        u8AddressNot = (uint8)(u8Address + 1U);
        /* Inverted value should be written to _NOT_ register. */
        u16WriteDataInv = (uint16)~u16WriteData;
        eReturnValue = Sbc_fs26_WriteRegister(TRUE, u8AddressNot, u16WriteDataInv);
    }
    /* Exit critical section. */
    SchM_Exit_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_01();

    return eReturnValue;
}

/* Computes Challenger Watchdog answer. */
static uint16 Sbc_fs26_WdComputeAnswer(uint16 u16Token)
{
    uint32 u32Mr = (uint32)u16Token; /* Monitoring result. */

    /* Simulates ALU Checker on the MCU side. */
    u32Mr *= 4U;
    u32Mr += 6U;
    u32Mr -= 4U;
    u32Mr = ~u32Mr;
    u32Mr /= 4U;

    return (uint16)u32Mr;
}

/* Check if watchdog refresh was successful. */
static Std_ReturnType Sbc_fs26_CheckWdgRefresh(void)
{
    Sbc_fs26_RxFrameType rxData = {0};        /* Response to the command. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    if ((SBC_FS26_WD_SIMPLE == Sbc_fs26_pConfigPtr->WatchdogType) || (SBC_FS26_WD_CHALLENGER == Sbc_fs26_pConfigPtr->WatchdogType))
    {
        eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &rxData);//1010 000 0000 0000//In the LDO control loop: 1101 0000 0000 0000

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            if (NULL_PTR != Sbc_fs26_pConfigPtr->Sbc_fs26_pWdRefreshFaultNotification)
            {
                Sbc_fs26_pConfigPtr->Sbc_fs26_pWdRefreshFaultNotification(rxData.u16ReadData);
                mprint("%s", "# FS26 Init OK \r\n");
            }

            if (SBC_FS26_FS_FS_WD_G_BAD_REFRESH == (rxData.u16ReadData & SBC_FS26_FS_FS_WD_G_MASK))//0x4000
            {
                eReturnValue = (Std_ReturnType)E_NOT_OK;
        		mprint("%s", "# FS26 refresh Not OK \r\n");
            }
        }
    }

    return eReturnValue;
}

static Std_ReturnType Sbc_fs26_ComputeReleaseFsxbValue(Sbc_fs26_FsOutputType eFsOutput)
{
    Sbc_fs26_RxFrameType rxData = {0};       /* Response to the command. */
    uint8 u8Index = 0U;                      /* Counter. */
    uint16 u16ReleaseWrite = 0U;             /* Value to be written to the FS_RELEASE_FS0B_FS1B register. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    /* Enter critical section. */
    SchM_Enter_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_05();
    eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_WD_TOKEN_ADDR, &rxData);

    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        for (u8Index = 0U; u8Index < 16U; u8Index++)
        {
            u16ReleaseWrite |= (uint16)(((rxData.u16ReadData >> (15U - u8Index)) & 1U) << u8Index);
        }

        u16ReleaseWrite = ~u16ReleaseWrite;
        /* Replace bits 15 to 13 with FS outputs code. */
        u16ReleaseWrite = ((uint16)eFsOutput & SBC_FS26_FS_RELEASE_FS_OUTPUT_MASK) | (u16ReleaseWrite & SBC_FS26_FS_RELEASE_WD_TOKEN_MASK);

        eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_RELEASE_FS0B_FS1B_ADDR, u16ReleaseWrite);
    }

    /* Exit critical section. */
    SchM_Exit_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_05();

    return eReturnValue;
}

#if (STD_ON == SBC_FS26_WAKEUP_API)
/* Create wake up source payload for configuring wake up from low-power mode */
static uint16 Sbc_fs26_CreateWakeupSrcPayload(Sbc_fs26_WuSrcType xWakeupSrc)
{
    uint16 u16WriteData = 0U;                /* Register value to write. */

    u16WriteData = (((TRUE == xWakeupSrc.bWk1WuEnabled) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_WK1WUEN_SHIFT) |
                (((TRUE == xWakeupSrc.bWk2WuEnabled) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_WK2WUEN_SHIFT) |
                (((TRUE == xWakeupSrc.bGpio1WuEnabled) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_GPIO1WUEN_SHIFT) |
                (((TRUE == xWakeupSrc.bGpio2WuEnabled) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_GPIO2WUEN_SHIFT) |
                (((TRUE == xWakeupSrc.bLdtWuEnabled) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_LDTWUEN_SHIFT) |
                (((TRUE == xWakeupSrc.bCsbWuEnabled) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_CSBWUEN_SHIFT);

    return u16WriteData;
}

/* Create wake up polarity payload for configuring wake up from low-power mode */
static uint16 Sbc_fs26_CreateWakeupPolPayload(Sbc_fs26_WuPolType xWakeupPol)
{
    uint16 u16WriteData = 0U;                /* Register value to write. */

    u16WriteData = (((TRUE == xWakeupPol.bWk1Polarity) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_WAKE1POL_SHIFT) |
                (((TRUE == xWakeupPol.bWk2Polarity) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_WAKE2POL_SHIFT) |
                (((TRUE == xWakeupPol.bGpio1Polarity) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_GPIO1WUPOL_SHIFT) |
                (((TRUE == xWakeupPol.bGpio2Polarity) ? (uint16)1U : (uint16)0U) << SBC_FS26_M_GPIO2WUPOL_SHIFT);

    return u16WriteData;
}
#endif /* (STD_ON == SBC_FS26_WAKEUP_API) */

#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
/* Check paramters for setting LDT*/
static Std_ReturnType Sbc_fs26_CheckParametersSetLDT(Sbc_fs26_LdtFuncType eLdtFunction,
                                                     Sbc_fs26_LdtModeType eLdtMode,
                                                     Sbc_fs26_LdtLpType eLdtLp)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    if ((SBC_FS26_LDTFUNC_FUNC5 < eLdtFunction) || ((SBC_FS26_LDTMODE_LONG != eLdtMode) &&
            (SBC_FS26_LDTMODE_SHORT != eLdtMode)) || ((SBC_FS26_LDTLP_LPOFF != eLdtLp) && (SBC_FS26_LDTLP_STANDBY != eLdtLp)))
    {
        eReturnValue = (Std_ReturnType)E_NOT_OK;
    }

    return eReturnValue;
}
#endif /* (STD_ON == SBC_FS26_LDT_FUNCTION_API) */

/* Check parameter for FsxbRelease*/
static Std_ReturnType Sbc_fs26_CheckParameterFsxbRelease(Sbc_fs26_FsOutputType eFsOutput)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    if ((SBC_FS26_FS_FS0B != eFsOutput) && (SBC_FS26_FS_FS1B != eFsOutput) && (SBC_FS26_FS_BOTH != eFsOutput))
    {
        eReturnValue = (Std_ReturnType)E_NOT_OK;
    }

    return eReturnValue;
}

/* Perform LBIST and ABIST tests. */
static Std_ReturnType Sbc_fs26_CheckLBistABist1(void)
{
    Sbc_fs26_RxFrameType rxData = {0};       /* Response to the command. */
    uint16 u16CheckMask = 0U;                /* Mask for reading of value. */
    uint16 u16CheckValue = 0U;               /* Expected value of the masked bits. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &rxData);
    u16CheckValue |= SBC_FS26_FS_ABIST1_PASS_PASS;

    if (TRUE == Sbc_fs26_pConfigPtr->bAsilDLevel)
    {
        u16CheckMask = rxData.u16ReadData & (SBC_FS26_FS_ABIST1_PASS_MASK | SBC_FS26_FS_LBIST_STATUS_MASK);

        if ((u16CheckMask != (u16CheckValue | SBC_FS26_FS_LBIST_STATUS_OK)) && (u16CheckMask != (u16CheckValue | SBC_FS26_FS_LBIST_STATUS_BYPASSED)))
        {
            eReturnValue |= (Std_ReturnType)E_NOT_OK;
        }
    }
    else
    {
        u16CheckMask = rxData.u16ReadData & SBC_FS26_FS_ABIST1_PASS_MASK;

        if (u16CheckMask != u16CheckValue)
        {
            eReturnValue |= (Std_ReturnType)E_NOT_OK;
        }
    }

    return eReturnValue;
}


/* Perform check if Reg corrupt or OTP corrupt  */
static Std_ReturnType Sbc_fs26_CheckRegAndOTPCorrupt(void)
{
    Sbc_fs26_RxFrameType rxData = {0};        /* Response to the command. */
    uint16 u16CheckMask = 0U;                 /* Mask for reading of value. */
    uint16 u16CheckValue = 0U;                /* Expected value of the masked bits. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxData);

    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        u16CheckMask = SBC_FS26_FS_OTP_CORRUPT_MASK | SBC_FS26_FS_REG_CORRUPT_MASK;
        u16CheckValue = SBC_FS26_FS_OTP_CORRUPT_NO_ERROR | SBC_FS26_FS_REG_CORRUPT_NO_ERROR;

        if (u16CheckValue != (rxData.u16ReadData & u16CheckMask))
        {
            eReturnValue = (Std_ReturnType)E_NOT_OK;
        }
    }

    return eReturnValue;
}

/* Writes all the INIT_FS registers of SBC device. */
static Std_ReturnType Sbc_fs26_InitFSConfigure(void)
{
    uint16 u16WriteData = 0U;                /* Register value to write. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    /* Write INIT_FS registers. */
    u16WriteData = (uint16) (Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonPreOvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonPreUvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonCoreOvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonCoreUvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonLdo1OvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonLdo1UvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonLdo2OvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe1Reg.u16VmonLdo2UvFs);
    eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_I_OVUV_SAFE_REACTION1_ADDR, u16WriteData);

    u16WriteData = (uint16) (Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonExtOvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonExtUvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonRefOvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonRefUvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonTrk2OvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonTrk2UvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonTrk1OvFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->ovuvSafe2Reg.u16VmonTrk1UvFs);
    eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_I_OVUV_SAFE_REACTION2_ADDR, u16WriteData);

    u16WriteData = (uint16) (Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16FccuCfg |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Fccu12FltPol |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Fccu1FltPol |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Fccu2FltPol |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Fccu12Fs |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Fccu1Fs |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Fccu2Fs |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Wake2LpPol |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16ErrmonFaultPol |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16ErrmonAckTime |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16ErrmonFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->safeInputsReg.u16Fccu12Filt);
    eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_I_SAFE_INPUTS_ADDR, u16WriteData);

    u16WriteData = (uint16) (Sbc_fs26_pConfigPtr->pcInitConfig->fssmReg.u16FltErrCntLimit |
            Sbc_fs26_pConfigPtr->pcInitConfig->fssmReg.u16FltErrFs |
            Sbc_fs26_pConfigPtr->pcInitConfig->fssmReg.u16RstbDur |
            Sbc_fs26_pConfigPtr->pcInitConfig->fssmReg.u16BackupFs0b |
            Sbc_fs26_pConfigPtr->pcInitConfig->fssmReg.u16BackupFs1b |
            Sbc_fs26_pConfigPtr->pcInitConfig->fssmReg.u16ClkMonDis |
            Sbc_fs26_pConfigPtr->pcInitConfig->fssmReg.u16Dis8s);
    eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_I_FSSM_ADDR, u16WriteData);

#if (SBC_FS26_EXTERNAL_WDG_USED == FALSE)
    u16WriteData = (uint16) (Sbc_fs26_pConfigPtr->pcInitConfig->wdCfgReg.u16WdErrLimit |
            Sbc_fs26_pConfigPtr->pcInitConfig->wdCfgReg.u16WdRfrLimit |
            Sbc_fs26_pConfigPtr->pcInitConfig->wdCfgReg.u16WdFs);
    eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_I_WD_CFG_ADDR, u16WriteData);

    u16WriteData = (uint16) (Sbc_fs26_pConfigPtr->pcInitConfig->wdwDurationReg.u16WdwPeriod |
            Sbc_fs26_pConfigPtr->pcInitConfig->wdwDurationReg.u16WdwDc |
            Sbc_fs26_pConfigPtr->pcInitConfig->wdwDurationReg.u16WdwRecovery);
    eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_WDW_DURATION_ADDR, u16WriteData);

    /* Change to new watchdog token configuration */
    eReturnValue |= Sbc_fs26_WdChangeToken(u16WdwToken);
#endif

    return eReturnValue;
}

static Std_ReturnType Sbc_fs26_DoInitRegister(void)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK; /* Status. */

    /* Perform LBIST & ABIST1 check. */
    eReturnValue = Sbc_fs26_CheckLBistABist1();

    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        /* Perform initialization of Init register  */
        eReturnValue = Sbc_fs26_InitFSConfigure();
    }

    return eReturnValue;
}


static Std_ReturnType Sbc_fs26_ExitDebugMode(void)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType rxData = {0};

    eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxData);

    /* EXIT_DBG_MODE = 1 */
    if (((Std_ReturnType)E_OK == eReturnValue) && (SBC_FS26_FS_DBG_MODE_DEBUG == (rxData.u16ReadData & SBC_FS26_FS_DBG_MODE_MASK)))
    //10 0000 0000 1010
    //10 0000 0000 0000
    {
        eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_STATES_ADDR, SBC_FS26_FS_EXIT_DBG_MODE_MASK);
    }

    return eReturnValue;
}

static Std_ReturnType Sbc_fs26_TimeWaitClearFault(const uint32 u32TimeValueUs)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK;
    volatile uint32 u32TimeOut = 0U;
    uint32 u32ElapsedTicks = 0U;
    uint32 u32CurrentTicks = 0U;
    volatile OsIf_CounterType eOsIfType = (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE;
    uint8 u8ErrorCounter = 0U;

    if(OSIF_COUNTER_DUMMY == eOsIfType)
    {
        (void)u32TimeValueUs;
        u32TimeOut = OsIf_MicrosToTicks(SBC_FS26_TIMEOUT_DURATION, (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);
    }
    else
    {
        u32TimeOut = OsIf_MicrosToTicks(u32TimeValueUs, (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);
    }

    u32CurrentTicks = OsIf_GetCounter((OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);

    /* Wait for the Fault Error Counter is decremented to 0 */
    do
    {
        u32ElapsedTicks += OsIf_GetElapsed(&u32CurrentTicks, (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);
    } while (u32ElapsedTicks <= u32TimeOut);

    eReturnValue = Sbc_fs26_GetFaultErrorCounterValue(&u8ErrorCounter);

    if (u8ErrorCounter > 0U)
    {
        eReturnValue |= (Std_ReturnType)E_NOT_OK;
    }

#if (STD_OFF == SBC_FS26_DISABLE_DEM_ERROR_REPORT)
    if ((uint32)STD_ON == Sbc_fs26_pConfigPtr->Sbc_fs26_DemConfig.state)
    {
        if ((Std_ReturnType)E_NOT_OK == eReturnValue)
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)Sbc_fs26_pConfigPtr->Sbc_fs26_DemConfig.id, DEM_EVENT_STATUS_FAILED);
        }
        else
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)Sbc_fs26_pConfigPtr->Sbc_fs26_DemConfig.id, DEM_EVENT_STATUS_PASSED);
        }
    }
#endif /* STD_OFF == SBC_FS26_DISABLE_DEM_ERROR_REPORT */

    return eReturnValue;
}

static Std_ReturnType Sbc_fs26_ClearFaultErrorCounter(const uint8 u8FaultErrorValue)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType rxData = {0};
    uint16 u16WdgRfrRequest = 0U;                   /* Expect number wdg refresh for decreasing fault error */
    uint8 u8WdgRfrLimit = 0U;                       /* Number of wdg refresh limit */
    const uint8 au8ArrayRfrLimitValue[4U] = {6U, 4U, 2U, 1U};
    const uint32 au32ArrayWindowPeriodToUs[16U] =
    {
        0U,
        1000U,
        2000U,
        3000U,
        4000U,
        6000U,
        8000U,
        12000U,
        16000U,
        24000U,
        32000U,
        64000U,
        128000U,
        256000U,
        512000U,
        1024000U
    };

    eReturnValue |= Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_I_WD_CFG_ADDR, &rxData);

    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        u8WdgRfrLimit = au8ArrayRfrLimitValue[(rxData.u16ReadData & SBC_FS26_FS_WD_RFR_LIMIT_MASK) >> SBC_FS26_FS_WD_RFR_LIMIT_SHIFT];
        u16WdgRfrRequest = (uint16)u8FaultErrorValue * ((uint16)u8WdgRfrLimit + 1U);
        eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR, &rxData);

        if (((Std_ReturnType)E_OK == eReturnValue) && (SBC_FS26_FS_WDW_PERIOD_INFINITE == (rxData.u16ReadData & SBC_FS26_FS_WDW_PERIOD_MASK)))
        {
            while ((u16WdgRfrRequest > 0U) && ((Std_ReturnType)E_OK == eReturnValue))
            {
                eReturnValue = Sbc_fs26_WdRefresh();
                u16WdgRfrRequest--;
            }
        }
        else
        {
            eReturnValue |= Sbc_fs26_TimeWaitClearFault(u16WdgRfrRequest * au32ArrayWindowPeriodToUs[(rxData.u16ReadData & SBC_FS26_FS_WDW_PERIOD_MASK) >> SBC_FS26_FS_WDW_PERIOD_SHIFT]);
        }
    }

    return eReturnValue;
}

/* Wait until Abist 2 done and pass*/
static Std_ReturnType Sbc_fs26_WaitAbist2DoneAndPass(void)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType rxData = {0};
    volatile uint32 u32TimeOut = 0U;
    uint32 u32ElapsedTicks = 0U;
    uint32 u32CurrentTicks = 0U;

    u32TimeOut = OsIf_MicrosToTicks(SBC_FS26_WAIT_ABIST2, (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);
    u32CurrentTicks = OsIf_GetCounter((OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);

    /* Wait for the test sequence DONE first */
    do
    {
        eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &rxData);
        u32ElapsedTicks += OsIf_GetElapsed(&u32CurrentTicks, (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);
    } while ((u32ElapsedTicks <= u32TimeOut) &&
            ((SBC_FS26_FS_ABIST2_DONE_PASS != (rxData.u16ReadData & SBC_FS26_FS_ABIST2_DONE_MASK))));

    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        /* Return E_NOT_OK if timeout or the Abist2 is not PASS */
        if ((u32ElapsedTicks > u32TimeOut) || (SBC_FS26_FS_ABIST2_PASS_PASS != (rxData.u16ReadData & SBC_FS26_FS_ABIST2_PASS_MASK)))
        {
            eReturnValue = (Std_ReturnType)E_NOT_OK;
        }
    }

    return eReturnValue;
}

static Std_ReturnType Sbc_fs26_DoWatchdogTriggerProcess(void)
{
    Sbc_fs26_RxFrameType rxData = {0};
    uint16 u16Answer = 0U;                   /* Calculated monitoring result. */
    uint16 u16ClearStatus = 0U;
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK;

    u16ClearStatus |= SBC_FS26_FS_BAD_WD_TIMING_MASK | SBC_FS26_FS_BAD_WD_DATA_MASK;//110 0000 0000
    /* Clear both (Data and Timing) Bad WD diagnostic bits before checking status */
    eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, u16ClearStatus);//110 0000 0000

    eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &rxData);
    //swkim, init phase: 001 0010 1011(Cleared)
    //In the LDO control loop: 1101 0000 0000 0000
    if ((Std_ReturnType)E_OK == eReturnValue)
    {
        bIsWdgTrigger = TRUE;

        switch (Sbc_fs26_pConfigPtr->WatchdogType)
        {
            case SBC_FS26_WD_DISABLED:
                eReturnValue = (Std_ReturnType)E_OK;
                break;
            case SBC_FS26_WD_SIMPLE:
                eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_WD_ANSWER_ADDR, u16WdwToken);
                //reset occurace point
                //token: 101 1010 1011 0010
                break;
            case SBC_FS26_WD_CHALLENGER:
                /* Enter critical section. */
                SchM_Enter_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_04();

                /* Synchronize with LFSR generator on the device. */
                eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_WD_TOKEN_ADDR, &rxData);

                if ((Std_ReturnType)E_OK == eReturnValue)
                {
                    u16Answer = Sbc_fs26_WdComputeAnswer(rxData.u16ReadData);
                    eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_WD_ANSWER_ADDR, u16Answer);
                }
                /* Exit critical section. */
                SchM_Exit_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_04();
                break;
            default:
                eReturnValue = (Std_ReturnType)E_NOT_OK;
                break;
        }

        bIsWdgTrigger = FALSE;
    }
    eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &rxData);
    //swkim, init phase:       001 0010 1011(Cleared) //In the LDO control loop: 1101 0000 0000 0000
    //swkim, after write reg : 101 0010 1011(error in the data)
    //swkim, challenger wdg	   001 0010 1011
    return eReturnValue;
}

static Std_ReturnType Sbc_fs26_CheckStateAndGotoInitFS(const uint16 u16DeviceFSState)
{
    Sbc_fs26_RxFrameType rxData = {0};
    Std_ReturnType eReturnValue = (Std_ReturnType)E_OK;
    uint16 u16WriteData = 0U;
    volatile uint32 u32TimeOut = 0U;
    uint32 u32ElapsedTicks = 0U;
    uint32 u32CurrentTicks = 0U;

    if (u16DeviceFSState != SBC_FS26_FS_FS_STATES_INIT_FS)
    {
        if (u16DeviceFSState > SBC_FS26_FS_FS_STATES_INIT_FS)
        {
            /* Prevent Watchdog trigger in order to prevent exiting InitFS state */
//            bGateWdgTrigger = TRUE; //test yj cheon

            /* GoTo_INIT = 1 */
            eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &rxData);
            u16WriteData = rxData.u16ReadData | SBC_FS26_FS_GOTO_INIT_INIT;
            eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, u16WriteData);
        }

        u32TimeOut = OsIf_MicrosToTicks(SBC_FS26_WAIT_INITFS, (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);
        u32CurrentTicks = OsIf_GetCounter((OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);

        /* Wait until device in Init FS state */
        do
        {
            eReturnValue |= Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxData);
            u32ElapsedTicks += OsIf_GetElapsed(&u32CurrentTicks, (OsIf_CounterType)SBC_FS26_TIMEOUT_OSIF_COUNTER_TYPE);
        } while ((u32ElapsedTicks <= u32TimeOut) && ((rxData.u16ReadData & SBC_FS26_FS_FS_STATES_MASK) != SBC_FS26_FS_FS_STATES_INIT_FS));

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            if (u32ElapsedTicks > u32TimeOut)
            {
                eReturnValue = (Std_ReturnType)E_NOT_OK;
            }
        }
    }

    return eReturnValue;
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/*================================================================================================*/
/**
* @brief        Initializes the FS26 driver. SID is 0x00.
* @details      Internally stores the run-time configuration.
*
* @param[in]    pConfig         Pointer to FS26 driver configuration set.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_Init_Activity */
Std_ReturnType Sbc_fs26_Init(const Sbc_fs26_ConfigType* pConfig)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    /* Check if already initialized. */
    if (TRUE == bIsInitialized)
    {
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_INIT, (uint8)SBC_FS26_E_MULTIPLE_INIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        /* Get a local copy of the driver initalization structure. */
#if (STD_ON == SBC_FS26_PRECOMPILE_SUPPORT)
        if (NULL_PTR == pConfig)
        {
            Sbc_fs26_pConfigPtr = &Sbc_fs26_PBCfgVariantPredefined;
#else
        if (NULL_PTR != pConfig)
        {
            Sbc_fs26_pConfigPtr = pConfig;
#endif /* STD_ON == SBC_FS26_PRECOMPILE_SUPPORT */
            u16WdwToken = Sbc_fs26_pConfigPtr->u16WatchdogToken;
            eReturnValue = (Std_ReturnType)E_OK;
        }
        else
        {
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
            (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_INIT, (uint8)SBC_FS26_E_PARAM_POINTER);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
        }

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            /* Device initialized. */
            bIsInitialized = TRUE;
            bIsWdgTrigger = FALSE;
//            bGateWdgTrigger = TRUE; //yjCheon
        }
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Configures the device. SID is 0x10.
* @details      Performs initialization checks (in INIT_FS or not, LBIST, ABIST1 are pass)
*               and writes all INIT_FS registers and watchdog configuration.
*               Closes initialization phase by sending first watchdog refresh.
*               Exit Debug mode (if available) and release Fsxb pin.
*               The device shall go to NORMAL state after executing this function.
*
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_InitDevice_Activity */
Std_ReturnType Sbc_fs26_InitDevice(void)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */
    Sbc_fs26_RxFrameType rxData = {0};
    uint16 u16WriteData = 0U;
    uint16 u16WindowPeriod = 0U;

    /* Check if initialized. */
    if (TRUE == bIsInitialized)
    {
        eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxData);//100(debug mode) 000000 01001(init FS)

        /* Return success immediately if the device is already in Normal FS state. Otherwise, go to failsafe configurations */
        if (((Std_ReturnType)E_OK == eReturnValue) && (SBC_FS26_FS_FS_STATES_NORMAL_FS != (rxData.u16ReadData & SBC_FS26_FS_FS_STATES_MASK)))
        {
            eReturnValue = Sbc_fs26_CheckStateAndGotoInitFS(rxData.u16ReadData & SBC_FS26_FS_FS_STATES_MASK);

            if ((Std_ReturnType)E_OK == eReturnValue)
            {
                eReturnValue = Sbc_fs26_DoInitRegister();
            }

            if ((Std_ReturnType)E_OK == eReturnValue)
            {
                /* Read and store Watchdog Period */
                eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR, &rxData);//11(Closed Window : 62.50 % / Open Window : 37.50 %) 00 1011(64msec)
                u16WindowPeriod = rxData.u16ReadData & SBC_FS26_FS_WDW_PERIOD_MASK;
                /* Change to Watchdog Period to Infinity to close InitFS phase */
                u16WriteData = rxData.u16ReadData & (~SBC_FS26_FS_WDW_PERIOD_MASK);
                eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_WDW_DURATION_ADDR, u16WriteData);

                /* Allow triggering watchdog */
                bGateWdgTrigger = FALSE;
                /* Close initialization phase by sending first watchdog refresh. */
//                eReturnValue |= Sbc_fs26_WdRefresh();//swkim
                /* Perform check REG_CORRUPT and OTP_CORRUPT */
                eReturnValue |= Sbc_fs26_CheckRegAndOTPCorrupt();
            }

            if ((Std_ReturnType)E_OK == eReturnValue)
            {
                /* Exit Debug mode if device in Debug mode */
                eReturnValue = Sbc_fs26_ExitDebugMode();
                /* Release FS pin */
                eReturnValue |= Sbc_fs26_FsxbRelease(SBC_FS26_FS_BOTH);
            }

            if ((SBC_FS26_FS_WDW_PERIOD_INFINITE != u16WindowPeriod) && ((Std_ReturnType)E_OK == eReturnValue))
            {
                /* Change watchdog period to initial configuration */
                u16WriteData = u16WindowPeriod | (rxData.u16ReadData & (~SBC_FS26_FS_WDW_PERIOD_MASK));
                eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_WDW_DURATION_ADDR, u16WriteData);

#if (FALSE == SBC_FS26_EXTERNAL_WDG_USED)
                if (NULL_PTR != Sbc_fs26_pConfigPtr->Sbc_fs26_pWdgNotification)
                {
                    Sbc_fs26_pConfigPtr->Sbc_fs26_pWdgNotification(Sbc_fs26_pConfigPtr->pcInitConfig->wdwDurationReg.u16WdwPeriod >> SBC_FS26_FS_WDW_PERIOD_SHIFT, Sbc_fs26_pConfigPtr->pcInitConfig->wdwDurationReg.u16WdwDc >> SBC_FS26_FS_WDW_DC_SHIFT);
                }
#endif
            }
        }
    }
    else
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_INITDEVICE, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Performs a read from a single FS26 register. SID is 0x01.
* @details      Performs a single read register based on provided address.
*               The response is returned in Sbc_fs26_RxFrameType structure.
*
* @param[in]    bIsFailSafe      TRUE if the register is Fail Safe.
* @param[in]    u8Address        Register address.
* @param[out]   pRxData          Pointer to structure holding the response from SBC.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_ReadRegister_Activity */
Std_ReturnType Sbc_fs26_ReadRegister(boolean bIsFailSafe,
                                     uint8 u8Address,
                                     Sbc_fs26_RxFrameType* pRxData)
{
    Sbc_fs26_TxFrameType txData =
    {
        bIsFailSafe,
        u8Address,
        SBC_FS26_COM_READ,
        0U
    };
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (NULL_PTR == pRxData)
    {
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_READREGISTER, (uint8)SBC_FS26_E_PARAM_POINTER);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_READREGISTER, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (SBC_FS26_MAX_REG_ADD < u8Address)
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_READREGISTER, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        eReturnValue = Sbc_fs26_TransferData(&txData, pRxData);
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Sends write command to the FS26. SID is 0x02.
*
* @param[in]    bIsFailSafe     TRUE if the register is Fail Safe.
* @param[in]    u8Address       Register address.
* @param[in]    u16WriteData    Register write value.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_WriteRegister_Activity */
Std_ReturnType Sbc_fs26_WriteRegister(boolean bIsFailSafe,
                                      uint8 u8Address,
                                      uint16 u16WriteData)
{
    Sbc_fs26_TxFrameType txData =
    {
        bIsFailSafe,
        u8Address,
        SBC_FS26_COM_WRITE,
        u16WriteData
    };
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_WRITEREGISTER, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (SBC_FS26_MAX_REG_ADD < u8Address)
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_WRITEREGISTER, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        eReturnValue = Sbc_fs26_TransferData(&txData, NULL_PTR);
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Sets device operating mode. SID is 0x03.
* @details      The FS26 provides three main operating modes:
*               - NORMAL mode: The system is fully functional with all power supplies enabled
*                 as required by the system as well as all the system functionality provided
*                 by the FS26 device is available. During the normal mode, the Fail Safe state machine
*                 is available and providing full monitoring and operation of all the safety features
*                 in the device.
*               - STANDBY mode: This is intended to be a low power ON mode, providing support
*                 to the minimum system requirements with low current consumption from the battery.
*                 During the standby mode, only the VPRE remain enabled to supply the microcontroller
*                 I/O rail. LDO1 and LDO2 can be enabled in this mode depending on OTP configuration.
*                 This mode is assumed to be a safe state with no critical activity and therefore
*                 the Fail-safe state machine is disabled to allow minimum current consumption of the system.
*               - LPOFF mode: this mode is intended to place the system in a fully OFF state with no
*                 system supplies active. Logic circuitry is supplied internally to allow proper wake up
*                 from any of the available wake-up mechanism, with the minimum current consumption possible.
*               The FS26 only supports switching from Normal mode to Low power mode as follow:
*               - Switching to standby mode is done from normal mode through pre standby mode.
*               - Switching to LPOFF mode is done from normal mode through pre LPOFF mode.
*
*               NOTE: Before entering any low-power mode make sure some wake-up source is enabled
*               (using Sbc_fs26_SetWakeup).
*
* @param[in]    eOpMode          Device operating mode.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_SetOperatingMode_Activity */
Std_ReturnType Sbc_fs26_SetOperatingMode(Sbc_fs26_OpModeType eOpMode)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    Sbc_fs26_WuSrcType xWakeupSrc={
//    		.bWk1WuEnabled=0,
			.bWk1WuEnabled=1,
    		.bWk2WuEnabled=1,
    	    .bGpio1WuEnabled=1,
    	    .bGpio2WuEnabled=1,
    	    .bLdtWuEnabled=0,
    	    .bCsbWuEnabled=0
    };
    Sbc_fs26_WuPolType xWakeupPol={
    	 .bWk1Polarity=0,
		.bWk2Polarity=0,
		.bGpio1Polarity=1,
		.bGpio2Polarity=0
    };


    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETOPERATINGMODE, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if ((SBC_FS26_OPMODE_STANDBY != eOpMode) && (SBC_FS26_OPMODE_LPOFF != eOpMode))
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETOPERATINGMODE, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
    	/* Wake up Setting*/
    	eReturnValue = Sbc_fs26_SetWakeup(xWakeupSrc,xWakeupPol);

    	/* Enter critical section. */
        SchM_Enter_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_02();

        /* Go to pre standby, or pre LPOFF. */
        eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_LP_REQ_ADDR, (uint16)eOpMode);

        if(SBC_FS26_OPMODE_STANDBY == eOpMode)
        {
            /* Go to standby from pre standby. */
            eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_LP_REQ_ADDR, SBC_FS26_FS_FS_LP_REQ_STANDBY);
        }
        else
        {
            /* Go to LPOFF from pre LPOFF. */
            eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_LP_REQ_ADDR, SBC_FS26_FS_FS_LP_REQ_LPOFF);
        }

        /* Exit critical section. */
        SchM_Exit_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_02();
    }

    return eReturnValue;
}

#if (STD_ON == SBC_FS26_LDT_FUNCTION_API)
/*================================================================================================*/
/**
* @brief        Sets long duration timer function. SID is 0x04.
* @details      FS26 features a long duration timer, with an integrated oscillator. The timer is
*               configurable by SPI and can operate in NORMAL and in Low Power modes. The timer is
*               based on a 24-bit counter, with a 32768Hz oscillator allowing a 1.0 second time base.
*               In normal operation, the timer can count up to 194 days, with 1 second resolution.
*               The timer functions are:
*               - Function 1: In normal mode, count and generate a flag or an Interrupt when
*                 the counter reaches the after run value.
*               - Function 2: In normal mode, count until the counter reaches the after run value
*                 and enters into low-power mode.
*               - Function 3: In normal mode, count until the counter reaches the after run value
*                 and enters into low-power mode. Once in low-power mode, count until the counter
*                 reaches the wake-up value and wakes up.
*               - Function 4: In low-power mode, count until the counter reaches the wake-up
*                 value and wakes up.
*               - Function 5: In low-power mode, count and do not wake-up unless the counter overflow
*                 occurs, or if the device wakes up by wake up input source.
*
*               NOTE: For functions 1-3 the timer is started automatically, for functions 4-5 the timer
*               starts as soon as the application enters low-power mode (using Sbc_fs26_SetOperatingMode).
*
*               NOTE: For functions 3-5 make sure LDT wake up is enabled (using Sbc_fs26_SetWakeup).
*
* @param[in]    eLdtFunction     LDT function.
* @param[in]    eLdtMode         LDT operation mode.
* @param[in]    u16AfterRun      LDT after run value (16 bits).
* @param[in]    u32WakeUp        LDT wake-up value (24 bits).
* @param[in]    eLdtLp           Low-power mode to go to for functions 2-3.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_SetLDT_Activity */
Std_ReturnType Sbc_fs26_SetLDT(Sbc_fs26_LdtFuncType eLdtFunction,
                               Sbc_fs26_LdtModeType eLdtMode,
                               uint16 u16AfterRun,
                               uint32 u32WakeUp,
                               Sbc_fs26_LdtLpType eLdtLp)
{
    uint16 u16WriteData = (uint16)eLdtFunction | (uint16)eLdtMode; /* Register value to write. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;          /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETLDT, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (((Std_ReturnType)E_NOT_OK == Sbc_fs26_CheckParametersSetLDT(eLdtFunction,eLdtMode, eLdtLp)) || (0x00FFFFFFU < u32WakeUp))
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETLDT, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        /* Write LDT configuration. */
        eReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_LDT_CTRL_ADDR, u16WriteData);

        /* Set low-power mode to go to for functions 2 to 3. */
        if((SBC_FS26_LDTFUNC_FUNC2 == eLdtFunction) || (SBC_FS26_LDTFUNC_FUNC3 == eLdtFunction))
        {
            eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_LDT_LPSEL_ADDR, (uint16)eLdtLp);
        }

        /* Set after run value for functions 1 to 3. */
        if (SBC_FS26_LDTFUNC_FUNC3 >= eLdtFunction)
        {
            eReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_LDT_CFG1_ADDR, u16AfterRun);
        }

        /* Set wake-up value for functions 3 and 4. */
        if((SBC_FS26_LDTFUNC_FUNC3 == eLdtFunction) || (SBC_FS26_LDTFUNC_FUNC4 == eLdtFunction))
        {
            eReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_LDT_CFG2_ADDR, (uint16)(u32WakeUp & 0x0000FFFFU));
            eReturnValue |= Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_LDT_CFG3_ADDR, (uint16)((u32WakeUp & 0x00FF0000U) >> 16));
        }

        /* Enable the counter. */
        if((Std_ReturnType)E_OK == eReturnValue)
        {
            u16WriteData |= SBC_FS26_M_LDT_EN_ENABLED;
            eReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_LDT_CTRL_ADDR, u16WriteData);
        }
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Reads actual Long Duration Timer value. SID is 0x05.
* @details      This function checks if the Long Duration Timer is running and reads the real-time value.
*
* @param[out]   pu32LdtValue       Pointer to Long Duration Timer value storage.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_GetLDTValue_Activity */
Std_ReturnType Sbc_fs26_GetLDTValue(uint32* pu32LdtValue)
{
    Sbc_fs26_RxFrameType rxData1 = {0};       /* Register received data. */
    Sbc_fs26_RxFrameType rxData2 = {0};       /* Register received data. */
    uint16 u16WriteData = 0U;                /* Register value to write. */
    uint32 u32TempValue = 0U;                /* LDT value. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (NULL_PTR == pu32LdtValue)
    {
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GETLDTVALUE, (uint8)SBC_FS26_E_PARAM_POINTER);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GETLDTVALUE, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        /* Read LDT configuration and status. */
        eReturnValue = Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_LDT_CTRL_ADDR, &rxData1);

        /* Check if the Long Duration Timer is running. */
        if(((Std_ReturnType)E_OK == eReturnValue) && (SBC_FS26_M_LDT_RUN_ENABLED == (rxData1.u16ReadData & SBC_FS26_M_LDT_RUN_MASK)))
        {
            /* Enter critical section. */
            SchM_Enter_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_03();
            /* Write LDT configuration for reading timer value. */
            u16WriteData = rxData1.u16ReadData | SBC_FS26_M_LDT_SEL_REALTIME;
            eReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_LDT_CTRL_ADDR, u16WriteData);
            /* Read timer value - CFG2 = 16 low bits, CFG3 = 8 high bits of the 24-bit value. */
            eReturnValue |= Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_LDT_CFG2_ADDR, &rxData1);
            eReturnValue |= Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_LDT_CFG3_ADDR, &rxData2);
            /* Exit critical section. */
            SchM_Exit_Sbc_fs26_SBC_FS26_EXCLUSIVE_AREA_03();
        }

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            u32TempValue = ((uint32)rxData2.u16ReadData) << 16;
            u32TempValue = (u32TempValue & 0xFFFF0000U) | rxData1.u16ReadData;
            *pu32LdtValue = u32TempValue;
        }
    }

    return eReturnValue;
}
#endif /* (STD_ON == SBC_FS26_LDT_FUNCTION_API) */

/*================================================================================================*/
/**
* @brief        Changes token of LFSR used for watchdog. SID is 0x06.
* @details      The watchdog token can be changed just during the INIT_FS phase (for challenger WD)
*               or during the OPEN watchdog window (for simple WD). Timing is up to the application!
*
* @param[in]    u16Token         New watchdog token, stored to run-time configuration if change was successful.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_WdChangeToken_Activity */
Std_ReturnType Sbc_fs26_WdChangeToken(uint16 u16Token)
{
    Sbc_fs26_RxFrameType rxData = {0};
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_WDCHANGETOKEN, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    /* Token 0x0000U not allowed, for simple watchdog also 0xFFFFU. */
    else if (((SBC_FS26_WD_SIMPLE == Sbc_fs26_pConfigPtr->WatchdogType) && (0xFFFFU == u16Token)) || (0x0000U == u16Token))
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_WDCHANGETOKEN, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        /* Write new watchdog token and check it was written correctly. */
        eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_WD_TOKEN_ADDR, u16Token);
        eReturnValue |= Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_WD_TOKEN_ADDR, &rxData);

        if (((Std_ReturnType)E_OK == eReturnValue) && (u16Token == rxData.u16ReadData))
        {
           /* Store watchdog token after written correctly. */
           u16WdwToken = u16Token;
        }
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Performs the watchdog refresh. SID is 0x07.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_WdRefresh_Activity */
Std_ReturnType Sbc_fs26_WdRefresh(void)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_WDREFRESH, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        if ((FALSE == bGateWdgTrigger) && (FALSE == bIsWdgTrigger))
        {
            eReturnValue = Sbc_fs26_DoWatchdogTriggerProcess();

            if ((Std_ReturnType)E_OK == eReturnValue)
            {
                /* Check if watchdog refresh was successful. */
                eReturnValue = Sbc_fs26_CheckWdgRefresh();
            }
        }
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Reads actual Fault Error Counter value. SID is 0x08.
*
* @param[out]   pu8FaultErrorCounterValue  Pointer to Fault Error counter value storage.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_GetFaultErrorCounterValue_Activity */
Std_ReturnType Sbc_fs26_GetFaultErrorCounterValue(uint8* pu8FaultErrorCounterValue)
{
    Sbc_fs26_RxFrameType rxData = {0};        /* Register received data. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (NULL_PTR == pu8FaultErrorCounterValue)
    {
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GETFAULTERRORCOUNTERVALUE, (uint8)SBC_FS26_E_PARAM_POINTER);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GETFAULTERRORCOUNTERVALUE, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_I_FSSM_ADDR, &rxData);

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            *pu8FaultErrorCounterValue = (uint8)((rxData.u16ReadData & SBC_FS26_FS_FLT_ERR_CNT_MASK) >> SBC_FS26_FS_FLT_ERR_CNT_SHIFT);
        }
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        FSxB release routine. SID is 0x09.
*
* @details      This function allow release FS0B pin or FS1B pin or both pins when these pins were asserted by the device before.
*               This function also checks all preconditions before it sends the register write command (LBIST_OK = ABIST1_OK = 1, launch ABIST2, remove fault and clear Fault Error Counter).
*               If any precondition is not met, the function returns E_NOT_OK.
*
* @param[in]    eFsOutput        FS output to release.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_FsxbRelease_Activity */
Std_ReturnType Sbc_fs26_FsxbRelease(Sbc_fs26_FsOutputType eFsOutput)
{
    uint8 u8ErrorCounter = 0U;               /* Fault Error Counter value. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */
    uint16 u16WriteData = 0U;

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_FSXBRELEASE, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if ((Std_ReturnType)E_NOT_OK == Sbc_fs26_CheckParameterFsxbRelease(eFsOutput))
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_FSXBRELEASE, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        /* Remove fault */
        /* Remove OVUV error */
        u16WriteData = ~SBC_FS26_FS_OVUV_REG_STATUS_DEFAULT;
        eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, u16WriteData);
        /* Remove OTP and REG corrupt error */
        u16WriteData = SBC_FS26_FS_REG_CORRUPT_ERROR | SBC_FS26_FS_OTP_CORRUPT_ERROR;
        eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_STATES_ADDR, u16WriteData);
        /* Remove FCCUx and ERRMON error */
        u16WriteData = SBC_FS26_FS_ERRMON_ERROR | SBC_FS26_FS_FCCU1_ERROR | SBC_FS26_FS_FCCU2_ERROR | SBC_FS26_FS_FCCU12_ERROR;
        eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY2_ADDR, u16WriteData);
        /* Remove RSTB Short to High error */
        u16WriteData = SBC_FS26_FS_RSTB_DIAG_SHORT;
        eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, u16WriteData);

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            /* Read Fault Error Counter and decrease to 0 */
            eReturnValue = Sbc_fs26_GetFaultErrorCounterValue(&u8ErrorCounter);
            eReturnValue |= Sbc_fs26_ClearFaultErrorCounter(u8ErrorCounter);
        }

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            /* Check LBIST_OK = ABIST1_OK = 1 */
            eReturnValue = Sbc_fs26_CheckLBistABist1();
        }

        /* Launch and check Abist On Demand if at least one regulator is set to launch */
        if (((Std_ReturnType)E_OK == eReturnValue) && ((uint16)0U != Sbc_fs26_pConfigPtr->pcInitConfig->u16Abist2Value))
        {
            /* Clear Abist2 status */
            eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, SBC_FS26_FS_ABIST2_DONE_PASS | SBC_FS26_FS_ABIST2_PASS_PASS);
            eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_ABIST_ON_DEMAND_ADDR, SBC_FS26_FS_LAUNCH_ABIST2_ABIST | Sbc_fs26_pConfigPtr->pcInitConfig->u16Abist2Value);
            eReturnValue |= Sbc_fs26_WaitAbist2DoneAndPass();
        }

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            /* RELEASE_FS0B_FS1B register filled with ongoing WD_TOKEN reversed and complemented */
            eReturnValue = Sbc_fs26_ComputeReleaseFsxbValue(eFsOutput);
        }
    }

    return eReturnValue;
}

#if (STD_ON == SBC_FS26_SET_REGULATOR_API)
/*================================================================================================*/
/**
* @brief        Sets state (enable/disable) of the selected voltage regulator. SID is 0x0A.
*
* @param[in]    eVreg            Voltage regulator.
* @param[in]    bEnable          State (enable = TRUE / disable = FALSE).
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_SetRegulatorState_Activity */
Std_ReturnType Sbc_fs26_SetRegulatorState(Sbc_fs26_RegOutputType eVreg,
                                          boolean bEnable)
{
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK;            /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETREGULATORSTATE, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (SBC_FS26_REG_VREF < eVreg)
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETREGULATORSTATE, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        eReturnValue = Sbc_fs26_WriteRegister(FALSE, bEnable ? SBC_FS26_M_REG_CTRL1_ADDR : SBC_FS26_M_REG_CTRL2_ADDR, (uint16)1U << (uint16)eVreg);
    }

    return eReturnValue;
}
#endif /* (STD_ON == SBC_FS26_SET_REGULATOR_API) */

#if (STD_ON == SBC_FS26_AMUX_CHANNEL_API)

/*================================================================================================*/
/**
* @brief        Configures analog multiplexer. SID is 0x0B.
* @details      The AMUX pin delivers internal voltage channels to the AMUX pin. Maximum AMUX output
*               voltage range is VDDIO. The analog multiplexer can be used in the system to monitor
*               critical parameters of the FS26 and the application.
*               AMUX divider selection is used only for VBST, VSUP, WAKE1, WAKE2, GPIO1, GPIO2
*               and BATSENSE pin voltages (see datasheet or Sbc_fs26_AmuxDivType type for details).
*
* @param[in]    eAmuxChannel     AMUX channel selection.
* @param[in]    eAmuxDiv         AMUX divider.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_SetAmux_Activity */
Std_ReturnType Sbc_fs26_SetAmux(Sbc_fs26_AmuxChanType eAmuxChannel,
                                Sbc_fs26_AmuxDivType eAmuxDiv)
{
    Sbc_fs26_RxFrameType rxData = {0};        /* Register received data. */
    uint16 u16WriteData = (uint16)eAmuxChannel | (uint16)eAmuxDiv | SBC_FS26_M_AMUX_EN_ENABLED;  /* Value to write. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETAMUX, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if ((SBC_FS26_AMUXCHAN_GPIO1_TEMP < eAmuxChannel) || ((SBC_FS26_AMUXDIV_LOW != eAmuxDiv) && (SBC_FS26_AMUXDIV_HIGH != eAmuxDiv)))
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETAMUX, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        /* Configure AMUX. */
        eReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_AMUX_CTRL_ADDR, u16WriteData);

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            eReturnValue = Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_AMUX_CTRL_ADDR, &rxData);

            if (SBC_FS26_M_AMUX_EN_DISABLED == (rxData.u16ReadData & SBC_FS26_M_AMUX_EN_MASK))
            {
                eReturnValue |= (Std_ReturnType)E_NOT_OK;
            }
        }
    }

    return eReturnValue;
}
#endif /* (STD_ON == SBC_FS26_AMUX_CHANNEL_API) */

#if (STD_ON == SBC_FS26_WAKEUP_API)
/*================================================================================================*/
/**
* @brief        Configures wake up from low-power mode. SID is 0x0C.
* @details      The system can Wake up from any of the Low Power modes via any of the selectable
*               wake up mechanism available in the device:
*               - WAKE1 and WAKE2 pins,
*               - GPIO1 and GPIO2 pins,
*               - Long Duration Timer (LDT) expiration (needed for proper Sbc_fs26_SetLDT functionality),
*               - SPI CS pin edge detection (needed for proper Sbc_fs26_SetOperatingMode functionality).
*               This function enables/disables all of the wake up sources and sets wake up polarity
*               for WAKE1/2 and GPIO1/2 wake up.
*
* @param[in]    xWakeupSrc       Wake up source (when source is TRUE = enabled).
* @param[in]    xWakeupPol       Wake up polarity (when source polarity is TRUE = low).
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_SetWakeup_Activity */
Std_ReturnType Sbc_fs26_SetWakeup(Sbc_fs26_WuSrcType xWakeupSrc,
                                  Sbc_fs26_WuPolType xWakeupPol)
{
    uint16 u16WriteData = 0U;                /* Register value to write. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_SETWAKEUP, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        u16WriteData = Sbc_fs26_CreateWakeupSrcPayload(xWakeupSrc);
        u16WriteData |= Sbc_fs26_CreateWakeupPolPayload(xWakeupPol);
        /* Configure Wake up. */
        eReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_WIO_CFG_ADDR, u16WriteData);
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Reads device wake up flags. SID is 0x0D.
* @details      This function reads device wake up flags and clears them if requested.
*               The device has dedicated wake up flags for WAKE1/2, GPIO1/2 and LDT sources,
*               but also reports general wake up status, which contains also sources such as
*               deep fail safe recovery, battery fail or SPI wake up (see datasheet).
*
* @param[in]    bClearFlags      TRUE = clear wake up flags after reading.
* @param[out]   pWakeupReason   Status of wake up flags.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_GetWakeup_Activity */
Std_ReturnType Sbc_fs26_GetWakeup(boolean bClearFlags,
                                  Sbc_fs26_WuReasonType* pWakeupReason)
{
    Sbc_fs26_RxFrameType rxData = {0};        /* Register received data. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (NULL_PTR == pWakeupReason)
    {
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GETWAKEUP, (uint8)SBC_FS26_E_PARAM_POINTER);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GETWAKEUP, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        eReturnValue = Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_WIO_FLG_ADDR, &rxData);

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            pWakeupReason->bWk1Flag = (1U == ((rxData.u16ReadData & SBC_FS26_M_WK1_I_MASK) >> SBC_FS26_M_WK1_I_SHIFT)) ? TRUE : FALSE;
            pWakeupReason->bWk2Flag = (1U == ((rxData.u16ReadData & SBC_FS26_M_WK2_I_MASK) >> SBC_FS26_M_WK2_I_SHIFT)) ? TRUE : FALSE;
            pWakeupReason->bGpio1Flag = (1U == ((rxData.u16ReadData & SBC_FS26_M_GPIO1_I_MASK) >> SBC_FS26_M_GPIO1_I_SHIFT)) ? TRUE : FALSE;
            pWakeupReason->bGpio2Flag = (1U == ((rxData.u16ReadData & SBC_FS26_M_GPIO2_I_MASK) >> SBC_FS26_M_GPIO2_I_SHIFT)) ? TRUE : FALSE;
            pWakeupReason->bLdtFlag = (1U == ((rxData.u16ReadData & SBC_FS26_M_LDT_I_MASK) >> SBC_FS26_M_LDT_I_SHIFT)) ? TRUE : FALSE;
            pWakeupReason->u8WuEvent = (uint8)((rxData.u16ReadData & SBC_FS26_M_WUEVENT_MASK) >> SBC_FS26_M_WUEVENT_SHIFT);

            if(TRUE == bClearFlags)
            {
                eReturnValue |= Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_WIO_FLG_ADDR, SBC_FS26_M_WU_CLR_CLEAR_ALL);
            }
        }
    }

    return eReturnValue;
}
#endif /* (STD_ON == SBC_FS26_WAKEUP_API) */

/*================================================================================================*/
/**
* @brief        Switch SBC device back to Init mode. SID is 0x11.
* @details      This function is used to switch device back to Init state and then users can re-configure
*               the Fail-safe register. To make sure every register is set before closing the Init phase,
*               the requesting watchdog refresh must be ignored. In order to trigger watchdog again, the user
*               must use Sbc_fs26_InitDevice() function after executing this function.
*
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_GotoInitFS_Activity */
Std_ReturnType Sbc_fs26_GotoInitFS(void)
{
    Sbc_fs26_RxFrameType rxData = {0};        /* Register received data. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */;
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GOTOINITFS, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxData);

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            eReturnValue = Sbc_fs26_CheckStateAndGotoInitFS(rxData.u16ReadData & SBC_FS26_FS_FS_STATES_MASK);
        }
    }

    return eReturnValue;
}

/*================================================================================================*/
/**
* @brief        Disable Watchdog during runtime. SID is 0x12.
* @details      This function is used to set Window Period Infinity which only be set in InitFS state.
*               The device will go to InitFS to set Window Period Infinity then switch back to Normal state at the end of function.
*
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_DisableWatchdog_Activity */
Std_ReturnType Sbc_fs26_DisableWatchdog(void)
{
    Sbc_fs26_RxFrameType rxData = {0};        /* Register received data. */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */
    uint16 u16WriteData = 0U;

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_DISABLEWATCHDOG, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        /* Infinite open window can be set during INIT_FS only */
        eReturnValue = Sbc_fs26_GotoInitFS();

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            eReturnValue |= Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR, &rxData);
            u16WriteData = rxData.u16ReadData & (~SBC_FS26_FS_WDW_PERIOD_MASK);
            eReturnValue |= Sbc_fs26_WriteRegisterInit(SBC_FS26_FS_WDW_DURATION_ADDR, u16WriteData);

            if ((Std_ReturnType)E_OK == eReturnValue)
            {
                /* Allow to trigger watchdog again after preventing trigger when go to InitFS state */
                bGateWdgTrigger = FALSE;
                /* Close InitFS phase */
                eReturnValue = Sbc_fs26_WdRefresh();
            }

            /* Release Fsxb to go to Normal state again */
            eReturnValue |= Sbc_fs26_FsxbRelease(SBC_FS26_FS_BOTH);
        }
    }

    return eReturnValue;
}

#if (STD_ON == SBC_FS26_ABIST2_CHECK_API)
/*================================================================================================*/
/**
* @brief        Perform Abist on demand (Abist2) check. SID is 0x13.
* @details      This check can be launched as soon as device is in Normal mode.
*               This feature is available for specific part numbers. To launch this
*               check, the user must select which monitoring has to be checked. It will return OK
*               only when the diagnostic on Abist2 is DONE and report PASS then.
*
* @param[in]    eVmonitor            Voltage to be checked.
*
* @return       Std_ReturnType  Return code.
*
* @api
*/
/** @implements   Sbc_fs26_PerformAbist2Check_Activity */
Std_ReturnType Sbc_fs26_PerformAbist2Check(Sbc_fs26_VoltageSupervisionType eVmonitor)
{
    Sbc_fs26_RxFrameType rxData = {0};            /* Register received data. */
    uint16 u16WriteData = 0U;                     /* Data to write */
    Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */

    if (FALSE == bIsInitialized)
    {
        /* Driver not initialized. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_PERFORMABIST2CHECK, (uint8)SBC_FS26_E_UNINIT);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else if (SBC_FS26_MOR_VEXT < eVmonitor)
    {
        /* Parameter out of range. */
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_PERFORMABIST2CHECK, (uint8)SBC_FS26_E_PARAM_RANGE);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxData);

        if ((Std_ReturnType)E_OK == eReturnValue)
        {
            if ((rxData.u16ReadData & SBC_FS26_FS_FS_STATES_MASK) > SBC_FS26_FS_FS_STATES_INIT_FS)
            {
                /* Clear Abist2 status */
                u16WriteData = SBC_FS26_FS_ABIST2_DONE_PASS | SBC_FS26_FS_ABIST2_PASS_PASS;
                eReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, u16WriteData);

                /* Select voltage to monitor and launch Abist2 check */
                u16WriteData = ((uint16)1U << (uint16)eVmonitor) | SBC_FS26_FS_LAUNCH_ABIST2_MASK;
                eReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_ABIST_ON_DEMAND_ADDR, u16WriteData);

                /* Wait until ABIST2 DONE and PASS */
                eReturnValue |= Sbc_fs26_WaitAbist2DoneAndPass();
            }
            else
            {
                eReturnValue = (Std_ReturnType)E_NOT_OK;
            }
        }
    }

    return eReturnValue;
}
#endif /* (STD_ON == SBC_FS26_ABIST2_CHECK_API) */

#if (STD_ON == SBC_FS26_VERSION_INFO_API)
/*================================================================================================*/
/**
* @brief        FS26 driver get version info function. SID is 0x0E.
* @details      Returns the version information of this module.
*
* @param[out]   pVersionInfo    Pointer to where to store the version information of this module.
*
* @return       void
*
* @api
*/
/** @implements   Sbc_fs26_GetVersionInfo_Activity */
void Sbc_fs26_GetVersionInfo(Std_VersionInfoType* pVersionInfo)
{
    if (NULL_PTR == pVersionInfo)
    {
#if (STD_ON == SBC_FS26_DEV_ERROR_DETECT)
        (void)Det_ReportError((uint16)SBC_FS26_MODULE_ID, (uint8)0, (uint8)SBC_FS26_SID_GETVERSIONINFO, (uint8)SBC_FS26_E_PARAM_POINTER);
#endif /* STD_ON == SBC_FS26_DEV_ERROR_DETECT */
    }
    else
    {
        pVersionInfo->vendorID = (uint16)SBC_FS26_VENDOR_ID;
        pVersionInfo->moduleID = (uint8)SBC_FS26_MODULE_ID;
        pVersionInfo->sw_major_version = (uint8)SBC_FS26_SW_MAJOR_VERSION;
        pVersionInfo->sw_minor_version = (uint8)SBC_FS26_SW_MINOR_VERSION;
        pVersionInfo->sw_patch_version = (uint8)SBC_FS26_SW_PATCH_VERSION;
    }
}
#endif /* STD_ON == SBC_FS26_VERSION_INFO_API */

/*================================================================================================*/
/**
* @brief        Deinitializes the FS26 driver. SID is 0x0F.
* @details      Clears the internal run-time configuration.
*
* @return       void
*
* @api
*/
/** @implements   Sbc_fs26_Deinit_Activity */
void Sbc_fs26_Deinit(void)
{
    /* Clear the local copy of the driver initialization structure. */
    Sbc_fs26_pConfigPtr = NULL_PTR;

    /* Driver not initialized. */
    bIsInitialized = FALSE;
}

#define SBC_FS26_STOP_SEC_CODE
/**
* @brief Include Memory mapping specification
*/
#include "Sbc_fs26_MemMap.h"


extern bool FS26_Init(void){

	Std_ReturnType eReturnValue = E_OK;

	eReturnValue = Sbc_fs26_Init(&sbcConfig_VS_0);
    eReturnValue |= Sbc_fs26_InitDevice();

	if(eReturnValue == E_OK){
		mprint("%s", "# FS26 Init OK \r\n");
		return true;
	}
	else
	{
		//mprint("%s", "# FS26 Init Not OK \r\n");
		return false;
	}
}

extern void FS26_Wakeup_parameter_set_Init(void){
//	xWakeupSrc.bWk1WuEnabled =1;
//	xWakeupSrc.bWk2WuEnabled =1;
//	xWakeupSrc.bGpio1WuEnabled =1;
//	xWakeupSrc.bGpio2WuEnabled =1;
//	xWakeupSrc.bLdtWuEnabled =1;
//	xWakeupSrc.bCsbWuEnabled =1;
}

/* ------------------------------------------------------------------------ 占쎈탵甕곌쑨�돪 獄쏉옙 占쎈�믭옙�뮞占쎈뱜 占쎈맙占쎈땾占쎈굶 */
#ifdef PRINT_MANAGER
extern char MNG_FS26(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __FUNCTION__);
                mprint("%s", "# 1:FS26_FS_STATES        2:LDO1 OFF         3:LDO1 ON      \r\n");
                mprint("%s", "# 4:LDO2 OFF              5:LDO2 ON          6:             \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit ----------------- \r\n");
            } break;


            //#####
            case 'T': break;
            case 'Y': break;
            case 'U': break;

            case 'G': break;
			case 'H': break;
			case 'J': break;
			case 'K': break;

            //#####
			case 'A':
				while (!DUart_IsRxChar('x'))
				{
					uint16 rx_data[3] = {0x0, 0x0, 0x0};
					if( Spi0_ReceiveData(rx_data) )
					{
						mprint( "\t ==> %5u (%04Xh),  %5u (%04Xh) \r\n", rx_data[1], rx_data[1], rx_data[2], rx_data[2]);
						mprint( "\t     %5.3f V        %5.3f V \r\n",  (2.5 * (rx_data[1] >> 0)) / 65535.0, (2.5 * (rx_data[2] >> 0)) / 65535.0);
					}
					else
					{
						mprint("%s", "\t [ERROR] \r\n");
					}
					Delay_ms(350);
				}
				break;
            case 'S':
				{
            		uint16 rx_data[3] = {0x0, 0x0, 0x0};
            		if( Spi0_ReceiveData(rx_data) )
            		{
            			mprint( "\t ==> %5u (%04Xh),  %5u (%04Xh) \r\n", rx_data[1], rx_data[1], rx_data[2], rx_data[2]);
            			mprint( "\t     %5.3f V        %5.3f V \r\n",  (2.5 * (rx_data[1] >> 0)) / 65535.0, (2.5 * (rx_data[2] >> 0)) / 65535.0);
            		}
            		else
            		{
            			mprint("%s", "\t [ERROR] \r\n");
            		}
				}
				break;

            //#####
            case '1':
				{
					uint8 tx_data[4] = {0x00, 0x00, 0x00, 0x00};

//					uint16 buffer[4096];
//					uint16 rx_data[4] = {0x00, 0x00, 0x00, 0x00};
//					memset(buffer, 0x00, sizeof(buffer));
//
//					for(uint32 ii=0; ii<ARRAY_LEN(buffer); ++ii)
//					{
//						Spi0_ReceiveData(rx_data);
//						buffer[ii] = rx_data[1];
//						Delay_us(200);
//					}
//
//					mprint("\t ================== [%d] ========================== \r\n", ARRAY_LEN(buffer));
//					for(uint32 ii=0; ii<ARRAY_LEN(buffer); ++ii)
//					{
//						mprint("%u\r\n", buffer[ii]);
//					}
//					mprint("%s", "\r\n");
					Std_ReturnType eReturnValue = (Std_ReturnType)E_NOT_OK; /* Status. */
					Sbc_fs26_RxFrameType rxData = {0};
					eReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_M_STATUS_ADDR, &rxData);
					if(eReturnValue == E_OK){
						mprint("%s", "# FS26 Sbc_fs26_ReadRegister OK \r\n");
						mprint("%04X, %02X\r\n", rxData.u16ReadData, rxData.u8DeviceStatus);
					}
					else
					{
						mprint("%s", "# FS26 Sbc_fs26_ReadRegister Not OK \r\n");
					}

					for(tx_data[0]; tx_data[0] <0xff; tx_data[0]=tx_data[0]+0x01){
						tx_data[3] = Sbc_fs26_CalcCrc(tx_data,(uint8)sizeof(tx_data));
						mprint("\t (%02X ): %04X h \r\n", tx_data[0],Spi0_ReceiveReg2(tx_data));
					}
					tx_data[0] = 0xae;
					tx_data[3] = 0xf7;
					mprint("\t (%02X ): %04X h \r\n", tx_data[0],Spi0_ReceiveReg2(tx_data));

				}
            	break;
            case '2':
				{
					Sbc_fs26_SetRegulatorState(SBC_FS26_REG_LDO1, FALSE );


//					uint16 buffer1[4096];
//					uint16 buffer2[4096];
//					uint16 rx_data[3] = {0x0, 0x0, 0x0};
//					memset(buffer1, 0x00, sizeof(buffer1));
//					memset(buffer2, 0x00, sizeof(buffer2));
//
//					for(uint32 ii=0; ii<ARRAY_LEN(buffer1); ++ii)
//					{
//						Spi0_ReceiveData(rx_data);
//						buffer1[ii] = rx_data[1];
//						buffer2[ii] = rx_data[2];
//						Delay_us(200);
//					}
//
//					mprint("\t ================== [%d] ========================== \r\n", ARRAY_LEN(buffer1));
//					for(uint32 ii=0; ii<ARRAY_LEN(buffer1); ++ii)
//					{
//						mprint("%u,%u\r\n", buffer1[ii], buffer2[ii]);
//					}
//					mprint("%s", "\r\n");
				}
            	break;
            case '3':
            	{
					Sbc_fs26_SetRegulatorState(SBC_FS26_REG_LDO1, TRUE );
            	}
            		break;
            case '4':
            	{
            		Sbc_fs26_SetRegulatorState(SBC_FS26_REG_LDO2, FALSE );
            	}
            	break;
            case '5':
            	{
            		Sbc_fs26_SetRegulatorState(SBC_FS26_REG_LDO2, TRUE );
            	}
            	break;


            //###########################
            case 'X': return 'M';  //Exit
        } // switch(toupper(key))
        mprint("%s", "Select> ");
        key = DUart_WaitCharBlocking();
        mprint("%c \r\n", key);
    } // while( true )
}


void WriteSBCControl(_SBC_data, _SBC_standby_data){
	SBC_Control_temp.SBC_SW_Refresh = _SBC_data;
	SBC_Control_temp.SBC_Stanby = _SBC_standby_data;
}
//############################################################# end Manage
#endif
