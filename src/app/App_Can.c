#include "App_Can.h"
#include "FlexCAN_Ip.h"
#include "Power_Ip.h"
#include "wkup.h"
#include "../sensor/FS26.h"
#include "../sensor/MC33772C.h"

#include "App_Analog_sensing.h"
#include "App_Cell_Balancing.h"
#include "App_Diag.h"
#include "App_SOC.h"
#include "App_FetCntl.h"
#include "App_EisCom.h"
#include "FlashBms.h"
#include "../Protocol.h"
#include "App_FetCntl.h"
#include "App_Sysmode.h"

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
static uint8_t g_instId;
static Flexcan_Ip_MsgBuffType g_rxMsg[E_MBOX_IDX_COUNT];
//static Sbc_fs26_WuSrcType xWakeupSrc{};
//static Sbc_fs26_WuPolType xWakeupPol{};

#define FET_ON 1
#define FET_OFF 0
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
static int AppCan_Start(void);
static int AppCan_Stop(void);
static Flexcan_Ip_MsgBuffType* AppCan_Receive(uint8_t _idx_mbox);
static uint8_t* AppCan_ReceiveBuffer(uint8_t _idx_mbox, uint32_t _canId);

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern bool AppCan_Init(uint8 _inst)
{
	static uint8 singletone = false;
	if( !singletone )
	{
		Flexcan_Ip_DataInfoType rx_info = {
							.msg_id_type = FLEXCAN_MSG_ID_STD,
							.data_length = 8u,
							.is_polling  = true,
							.is_remote   = false
						};
		singletone = true;
		g_instId   = _inst;

		FlexCAN_Ip_ConfigRxMb(g_instId, E_MBOX_IDX_FET_CTRL,     &rx_info, E_CAN_ID_FET_CTRL);
		FlexCAN_Ip_ConfigRxMb(g_instId, E_MBOX_IDX_BALANCE_CTRL, &rx_info, E_CAN_ID_BALANCE_CTRL);
		FlexCAN_Ip_ConfigRxMb(g_instId, E_MBOX_IDX_POWER_CTRL,   &rx_info, E_CAN_ID_POWER_CTRL);
		FlexCAN_Ip_ConfigRxMb(g_instId, E_MBOX_IDX_SOC_WRITE,    &rx_info, E_CAN_ID_SOC_WRITE);
		FlexCAN_Ip_ConfigRxMb(g_instId, E_MBOX_IDX_EIS_CTRL,     &rx_info, E_CAN_ID_EIS_CTRL);
		FlexCAN_Ip_ConfigRxMb(g_instId, E_MBOX_IDX_SBC_Deb_CTRL, &rx_info, E_CAN_ID_SBC_Deb_CTRL);
		FlexCAN_Ip_ConfigRxMb(g_instId, E_MBOX_IDX_CLEAR_CTRL, &rx_info, E_CAN_ID_Clear_CTRL);
		AppCan_Start();
	}
	return true;
}

static int AppCan_Start(void)
{
	Flexcan_Ip_StatusType status;

	status = FlexCAN_Ip_SetStartMode(g_instId);
	if (status != FLEXCAN_STATUS_SUCCESS)
	{
		TRACEerr("[Start] status: %d", status);
		return -1;
	}
	return 0;
}

static int AppCan_Stop(void)
{
	Flexcan_Ip_StatusType status;

	status = FlexCAN_Ip_SetStopMode(g_instId);
	if (status != FLEXCAN_STATUS_SUCCESS)
	{
		TRACEerr("[Stop] status: %d", status);
		return -1;
	}
	return 0;
}


extern bool AppCan_Send(uint32 _id, uint8* _pdata, uint8 _len)
{
	Flexcan_Ip_StatusType   status;
	Flexcan_Ip_DataInfoType tx_info = {
			.msg_id_type = FLEXCAN_MSG_ID_STD,
			.data_length = _len,
			.is_polling = true,
			.is_remote = false
	};

	/* # CAN Tx wait */
	/* while (FlexCAN_Ip_GetTransferStatus(g_instId, E_MBOX_IDX_TX) != FLEXCAN_STATUS_SUCCESS) { */
	/* 	FlexCAN_Ip_MainFunctionWrite(g_instId, E_MBOX_IDX_TX); */
	/* } */
	/* FlexCAN_Ip_Send(g_instId, E_MBOX_IDX_TX, &tx_info, _id, _pdata); */

	/* # 수정> timeout 되게 수정 */
	status = FlexCAN_Ip_SendBlocking(g_instId, E_MBOX_IDX_TX, &tx_info, _id, _pdata, 50);
	if ( status != FLEXCAN_STATUS_SUCCESS)
	{
		/* TRACEerr("[AddTxMessage] status: %d", status); */
		return false;
	}
	return true;
}
extern void AppCan_TxProcess(void)
{
	PK_MASTERt* pkm = &ga_pkStore.master;
	bool is_comm = false;

	is_comm = AppCan_Send(E_CAN_ID_CELL_V, (uint8_t*)&pkm->Cell_V, sizeof(pkm->Cell_V));

	pkm->Status.IG = !Siul2_Dio_Ip_ReadPin(IGN_Status_PORT , IGN_Status_PIN);

	if( is_comm )
		AppCan_Send(E_CAN_ID_STATUS, (uint8_t*)&pkm->Status, sizeof(pkm->Status));

    if( is_comm )
    	AppCan_Send(E_CAN_ID_CURRENT, (uint8_t*)&pkm->Current, sizeof(pkm->Current));

    if( is_comm )
    	AppCan_Send(E_CAN_ID_CELL_T, (uint8_t*)&pkm->Cell_T, sizeof(pkm->Cell_T));

	if( is_comm )
		AppCan_Send(E_CAN_ID_TEMPER, (uint8_t*)&pkm->Temper, sizeof(pkm->Temper));

	if( is_comm )
		AppCan_Send(E_CAN_ID_PACK_V1, (uint8_t*)&pkm->Pack_V1, sizeof(pkm->Pack_V1));


    pkm->Pack_V2.KL30  =  App_KL30_read();   /* uPackV_Back */
    pkm->Pack_V2.KL30B =  App_KL30B_read();  /* uPackV_Front */
    if( is_comm )
    	AppCan_Send(E_CAN_ID_PACK_V2, (uint8_t*)&pkm->Pack_V2, sizeof(pkm->Pack_V2));


    pkm->BalanceStatus._value = App_Cell_BalancingSts();
    if( is_comm )
    	AppCan_Send(E_CAN_ID_BALANCE_STATUS, (uint8_t*)&pkm->BalanceStatus, sizeof(pkm->BalanceStatus));

    pkm->Version.major = VER_FW_MAJOR;
    pkm->Version.minor = VER_FW_MINOR;
    pkm->Version.patch = VER_FW_PATCH;
    if( is_comm )
    	AppCan_Send(E_CAN_ID_VERSION, (uint8_t*)&pkm->Version, sizeof(pkm->Version));

    /* 100ms, 1000ms 진단되고 있음.
    */
    if( is_comm )
    	AppCan_Send(E_CAN_ID_DIAGNOSIS, (uint8_t*)&pkm->Diagnosis, sizeof(pkm->Diagnosis));

    /* */
    pkm->Capacity.charge    = (uint32_t)(gp_FlashBms->total_charge * 10.0);      /* Ah */
    pkm->Capacity.discharge = (uint32_t)(gp_FlashBms->total_discharge * 10.0);   /* Ah */
    if( is_comm )
    	AppCan_Send(E_CAN_ID_CAPACITY, (uint8_t*)&pkm->Capacity, sizeof(pkm->Capacity));

    /* #### EIS 전송 */
    /*   				Ready   Busy	Success */
    /*   Boot Complet	H		L		L */
    /*   Meas Start		H		H		L */
    /*   Meas Complet	H		H		H */
    /*   				H		L		H(Short time) */
    pkm->EisStatus.val.busy    = (uint8)Siul2_Dio_Ip_ReadPin(EIS_BUSY_TXBMS_PORT,    EIS_BUSY_TXBMS_PIN);
	pkm->EisStatus.val.ready   = (uint8)Siul2_Dio_Ip_ReadPin(EIS_READY_TXBMS_PORT,   EIS_READY_TXBMS_PIN);
	pkm->EisStatus.val.success = (uint8)Siul2_Dio_Ip_ReadPin(EIS_SUCCESS_TXBMS_PORT, EIS_SUCCESS_TXBMS_PIN);
	if( is_comm )
		AppCan_Send(E_CAN_ID_EIS_STATUS, (uint8_t*)&pkm->EisStatus, sizeof(pkm->EisStatus));

    pkm->Condition1.CoulombCounting = App_CoulombCounting_read();
    /* pkm->Condition1.SOC = batteryInfo.battery_soc * 1000; */
    /* pkm->Condition1.SOH = batteryInfo.battery_soh_avg * 1000; */
    if( is_comm )
    	AppCan_Send(E_CAN_ID_CONDITION1, (uint8_t*)&pkm->Condition1, sizeof(pkm->Condition1));
    if( is_comm )
		AppCan_Send(E_CAN_ID_CONDITION2, (uint8_t*)&pkm->Condition2, sizeof(pkm->Condition2));

    /* 기타 IO - 값 */
	pkm->IoStatus.fet_EN   = Siul2_Dio_Ip_ReadPin(EN_2ED2410_PORT,  EN_2ED2410_PIN);
	pkm->IoStatus.fet_inA  = Siul2_Dio_Ip_ReadPin(D_FET_STATUS_PORT, D_FET_STATUS_PIN);
	pkm->IoStatus.fet_inB  = Siul2_Dio_Ip_ReadPin(C_FET_STATUS_PORT, C_FET_STATUS_PIN);
	pkm->IoStatus.fet_INT  = Siul2_Dio_Ip_ReadPin(INT_2ED2410_PORT, INT_2ED2410_PIN);
	pkm->IoStatus.fet_DG1  = Siul2_Dio_Ip_ReadPin(DG1_2ED2410_PORT, DG1_2ED2410_PIN);
	pkm->IoStatus.fet_DG2  = Siul2_Dio_Ip_ReadPin(DG2_2ED2410_PORT, DG2_2ED2410_PIN);
	pkm->IoStatus.KL30B_PC = Siul2_Dio_Ip_ReadPin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN);
    if( is_comm )
		AppCan_Send(E_CAN_ID_IO_STATUS, (uint8_t*)&pkm->IoStatus, sizeof(pkm->IoStatus));
}

static Flexcan_Ip_MsgBuffType* AppCan_Receive(uint8_t _idx_mbox)
{
	if( FlexCAN_Ip_Receive(g_instId, _idx_mbox, &(g_rxMsg[_idx_mbox]), false) == FLEXCAN_STATUS_SUCCESS )
	{
		return &(g_rxMsg[_idx_mbox]);
	}
	return NULL;
}
static uint8_t* AppCan_ReceiveBuffer(uint8_t _idx_mbox, uint32_t _canId)
{
	if( FlexCAN_Ip_Receive(g_instId, _idx_mbox, &(g_rxMsg[_idx_mbox]), false) == FLEXCAN_STATUS_SUCCESS )
	{
		if( g_rxMsg[_idx_mbox].msgId == _canId )
			return g_rxMsg[_idx_mbox].data;
	}
	return NULL;
}
extern void AppCan_RxProcess(void)
{
	uint8_t* pdt;
	uint8_t mask_select;
	bcc_status_t result;
	int16_t status_num;

	if( (pdt = AppCan_ReceiveBuffer(E_MBOX_IDX_FET_CTRL, E_CAN_ID_FET_CTRL)) != NULL )
	{
		PK_FET_CTRLt* pc = (PK_FET_CTRLt*)&(pdt[0]);
		if( pc->_value )
		{
//			if( pc->val & CAN_RX_MESSAGE_FET_POWER_ON_COMMAND_BIT_MASK)
//			{
//				App_FetCntl_PowerOn();
//				pc->val = pc->val & CAN_RX_MESSAGE_FET_POWER_ON_COMMAND_BIT_NEGATIVE_MASK;}
//			else if( pc->val & CAN_RX_MESSAGE_FET_POWER_OFF_COMMAND_BIT_MASK )
//			{
//				App_FetCntl_PowerOff();
//				pc->val = pc->val & CAN_RX_MESSAGE_FET_POWER_OFF_COMMAND_BIT_NEGATIVE_MASK;
//			}
			if( pc->val.power_on)
				{
				App_FetCntl_PowerOn();
				pc->val.power_off = FALSE;}
			else if( pc->val.power_off )
			{
				App_FetCntl_PowerOff();
				pc->val.power_on = FALSE;}

			if( pc->val.charge_on ){
				App_FetCntl_PowerChargeOn();
				pc->val.charge_off = FALSE;}
			else if( pc->val.charge_off ){
				App_FetCntl_PowerChargeOff();
				pc->val.charge_on=FALSE;}

			if( pc->val.discharge_on ){
				App_FetCntl_PowerDischargeOn();
				pc->val.discharge_off=FALSE;}
			else if( pc->val.discharge_off ){
				App_FetCntl_PowerDischargeOff();
				pc->val.discharge_on=FALSE;}
		}
	}

	if( (pdt = AppCan_ReceiveBuffer(E_MBOX_IDX_BALANCE_CTRL, E_CAN_ID_BALANCE_CTRL)) != NULL )
	{
		App_Cell_Balancing(pdt[0], pdt[1], pdt[2], pdt[3], pdt[4]);
	}

	if( (pdt = AppCan_ReceiveBuffer(E_MBOX_IDX_SBC_Deb_CTRL, E_CAN_ID_SBC_Deb_CTRL)) != NULL )
		{
		PK_SBC_CTRLt* sbcc = (PK_SBC_CTRLt*)&(pdt[0]);


			WriteSBCControl(sbcc->SBC_SW_Refresh,sbcc->SBC_Stanby );

			if (sbcc->SBC_Stanby){
//				Siul2_Dio_Ip_WritePin(CAN0_STB_PORT,CAN0_STB_PIN,0);
//				Delay_ms(10);
//				Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_STANDBY);
				status_num = 5; //Sleep
				mask_select=true;
				Delay_ms(10);
//				WKUP1_Mask_Set(mask_select);
//				WKUP2_Mask_Set(mask_select);
//				WKUP3_Mask_Set(mask_select);
//				MC33772C_Sleep();
				updateSystemState(status_num);


			}
			if (sbcc->SBC_SW_Refresh){
				Sbc_fs26_WdRefresh();
			}
			if (sbcc->SBC_WD_Disable){
				Sbc_fs26_DisableWatchdog();
				App_FetCntl_PowerOff();
			}

			if (sbcc->SBC_Run_Signal){
				mask_select=false;
//				WKUP1_Mask_Set(mask_select);
//				WKUP2_Mask_Set(mask_select);
//				WKUP3_Mask_Set(mask_select)
				Delay_ms(10);
				updateSystemState(APPLICATION);
				/*Sbc_fs26_GotoInitFS();
				Delay_ms(10);
				FS26_Init();
				Delay_ms(10);

				MC33772C_Wakeup();
				Delay_ms(10);*/
//				Siul2_Dio_Ip_WritePin(CAN0_STB_PORT,CAN0_STB_PIN,1);
			}
			if (sbcc->PTC_ON){
//				Siul2_Dio_Ip_WritePin(PTC_PWM_PORT, PTC_PWM_PIN, 1);
				Siul2_Dio_Ip_WritePin(PTC_EN_PORT, PTC_EN_PIN, 1);
			}
			else{
//				Siul2_Dio_Ip_WritePin(PTC_PWM_PORT, PTC_PWM_PIN, 0);
				Siul2_Dio_Ip_WritePin(PTC_EN_PORT, PTC_EN_PIN, 0);
			}

		}

	if( (pdt = AppCan_ReceiveBuffer(E_MBOX_IDX_CLEAR_CTRL, E_CAN_ID_Clear_CTRL)) != NULL )
		{
			PK_Clear_CTRLt* pc = (PK_Clear_CTRLt*)&(pdt[0]);

			if( pc->diag_cmd_clear){
//				Siul2_Dio_Ip_WritePin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN, 1);
				ga_pkStore.master.Status.CmdClear = 1;}
			else{
//				Siul2_Dio_Ip_WritePin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN, 0);
				ga_pkStore.master.Status.CmdClear = 0;}

			if( pc->diag_force_clear){
//				Siul2_Dio_Ip_WritePin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN, 1);
				App_DiagClear();
			}
			else{}
//				Siul2_Dio_Ip_WritePin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN, 0);

		}

	if( (pdt = AppCan_ReceiveBuffer(E_MBOX_IDX_POWER_CTRL, E_CAN_ID_POWER_CTRL)) != NULL )
	{
		PK_SLEEP_CTRLt* pc = (PK_SLEEP_CTRLt*)&(pdt[0]);

		if( pc->ctrl.KL30B_on)
			Siul2_Dio_Ip_WritePin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN, 1);
		else
			Siul2_Dio_Ip_WritePin(WAKEUP_FROM_MCU_PORT, WAKEUP_FROM_MCU_PIN, 0);

		if (pc->ctrl.sleep_req) {
			if (pc->time == 0)
				pc->time = 1;
			Wkup_Time_write(pc->time);
			/* Init MCU MC_RGM part of the registers, Init Power Management Controller and Disable the padkeeping */
			Power_Ip_Init(&Power_Ip_HwIPsConfigPB);
			/* Set power to run mode which include enable last mile regulator and other PMC configuration */
			Power_Ip_SetMode(&Power_Ip_aModeConfigPB[0]);
			/*Enter standy*/
			Wkup_EnterStandby();
		}
		else
		{
			;
		}
	}

	if( (pdt = AppCan_ReceiveBuffer(E_MBOX_IDX_SOC_WRITE, E_CAN_ID_SOC_WRITE)) != NULL )
	{
		uint16_t temp=0;

		temp = pdt[1];
		temp = temp<<8;
		temp = pdt[0]|temp;

		WriteSOC(((float)temp)/1000);
//		WriteSOC((float)(((pdt[0] | temp)) / 1000));
	}

	if( (pdt = AppCan_ReceiveBuffer(E_MBOX_IDX_EIS_CTRL, E_CAN_ID_EIS_CTRL)) != NULL )
	{
		PK_EIS_CTRLt* pc = (PK_EIS_CTRLt*)&(pdt[0]);

		if (pc->start == 0x2)
			Siul2_Dio_Ip_WritePin(EIS_MCU_POWER_PORT, EIS_MCU_POWER_PIN, 1);
		if (pc->stop == 0x2)
			Siul2_Dio_Ip_WritePin(EIS_MCU_POWER_PORT, EIS_MCU_POWER_PIN, 0);

		/* 기타 EIS 테스트 명령 */
		if (pc->ping)
			EisCom_SendPacket(E_PK_OP_PING, NULL, 0);
		else if (pc->cancle)
			EisCom_SendPacket(E_PK_OP_EIS_CANCEL, NULL, 0);
		else if(pc->measure)
		{
			PK_EIS_MEASURE_BMS_REQt req;
			req.packvolt = 14.03 * 100;
			req.temperature = 25.02 * 100;
			req.soc = 90.0 * 10;
			EisCom_SendPacket(E_PK_OP_EIS_MEASURE, (uint8_t*)&req, sizeof(req));
		}
	}
}


/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#if PRINT_MANAGER
extern char MNG_AppCan(void) {
    char key = 'M';

    while (true) {
        switch (toupper(key)) {
            case 'M':
            case ' ': {
                mprint("\r\n-------------- [TEST] %-16s --------------\r\n", __func__);
                mprint("%s", "#    > 1:                                                  \r\n");
                mprint("%s", "# \r\n----------------- M: Menu   X: Exit -----------------\r\n");
            } break;

            /* ##### */
            case '1': break;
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



