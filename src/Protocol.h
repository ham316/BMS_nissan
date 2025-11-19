/**
 * @file       Protocol.h
 * @brief      PC 연동 테스트 프로토콜
 * @author     HDC
 * @note       EIS - PC
 * @date       2023.06.30
 *
*/
#pragma once
#include "_global.h"

/*  ####### 통신 프로토콜 ######## - little endian */
/* [------------- HEADER ------] [---- BODY  ----] [--- TAIL ---] */
/* [STX] [DataLength] [OPCODE]      [Data]           [CRC] */
/* --1------2(L|H)--------1------------n---------------2(L|H)--- */
/*
*  STX    - 1 byte> 0x02
*  LENGTH - 2 byte> STX를 제외한 전체 길이
*  OPCODE - 1 byte
*  Data   - n byte
*  CRC16  - 2 byte> LENGTH ~ DATA (crc16-modbus)
*/
typedef enum _E_PK_ERR {
    E_PK_ERR_DATALENGTH = -1,  /* 데이터 길이 오류 */
    E_PK_ERR_CHECKSUM   = -2,  /* 체크섬 오류 */
    E_PK_ERR_OPCODE     = -3,  /* OP 코드 오류 */
    E_PK_ERR_FIND_STX   = -4,  /* STX 찾기 실패 - C# 변환하면서 추가해놓은것 */
    E_PK_ERR_REMAIN     = -5,  /* 데이터 수신 완료 안됨 */
} E_PK_ERROR;

typedef enum _E_PK  /* 통신관련 정의 */
{
    E_PK_MAX_PACKET_SIZE = MAX_PACKET_SIZE, /* (2048 + 32), // */
    E_PK_STX             = 0x02,
	E_PK_ETX             = 0x03,

    /* ############################# */
    E_PK_OP_NONE                   = 0x00,
	E_PK_OP_EIS_INFO               = 0x01,

	/* ############################# */
	E_PK_OP_EIS_RAW_REQ            = 0x10,
	E_PK_OP_EIS_RAW_RES            = 0x11,
	E_PK_OP_EIS_RAW_CLEAR          = 0x13,


	/* ############################# */
	E_PK_OP_OFFSET_READ            = 0x94,
	E_PK_OP_OFFSET_WRITE           = 0x95,
	E_PK_OP_ERROR_CLEAR            = 0x96,
	E_PK_OP_CONTROL_IG             = 0x97,
	E_PK_OP_CONTROL_CMD_CLEAR      = 0x98,
	E_PK_OP_SET_VALUE_F8           = 0x99,

	/* ############################# */
	E_PK_OP_PARAMETER_READ         = 0xA0,
	E_PK_OP_PARAMETER_WRITE        = 0xA1,
	E_PK_OP_TABLE_READ             = 0xA2,
	E_PK_OP_TABLE_WRITE            = 0xA3,

	E_PK_OP_TABLE_NTC10K_READ      = 0xA4,
	E_PK_OP_TABLE_NTC10K_WRITE     = 0xA5,
	E_PK_OP_TABLE_OCV_READ         = 0xA6,
	E_PK_OP_TABLE_OCV_WRITE        = 0xA7,
	E_PK_OP_TABLE_DCIR10_READ      = 0xA8,
	E_PK_OP_TABLE_DCIR10_WRITE     = 0xA9,
	E_PK_OP_TABLE_RS_plusRCT_READ  = 0xAA,
	E_PK_OP_TABLE_RS_plusRCT_WRITE = 0xAB,
	E_PK_OP_TABLE_RCT_divRS_READ   = 0xAC,
	E_PK_OP_TABLE_RCT_divRS_WRITE  = 0xAD,

	/* ############################# */
	E_PK_OP_EIS_CANCEL         = 0xB0,
	E_PK_OP_EIS_MEASURE        = 0xB1,
	E_PK_OP_EIS_SENDDATA       = 0xB2,
	E_PK_OP_EIS_RSRCT          = 0xB3,

    /* ############################# 업그레이드(아래 OP코드 절대 수정하면 안됨) */
    E_PK_OP_UPDATE_START       = 0xF0,
    E_PK_OP_UPDATE_START_RES   = 0xF1,
    E_PK_OP_UPDATE_DATA        = 0xF2,
    E_PK_OP_UPDATE_DATA_RES    = 0xF3,
    E_PK_OP_UPDATE_END         = 0xF4,
    E_PK_OP_UPDATE_END_RES     = 0xF5,

    /* ############################# 버전정보 (아래 OP코드 절대 수정하면 안됨) */
    E_PK_OP_PING               = 0xFA,  /* PING 요청, 응답 */
    E_PK_OP_VERSION            = 0xFB,  /* 버전정보 요청, 응답 */
	E_PK_OP_TIMESYNC           = 0xFC,  /* 시간 동기화 */
    E_PK_OP_RESTART            = 0xFD,  /* 재시작 요청, 응답 */
	E_PK_OP_STRING             = 0xFE,  /* 스트링형식 전송 - 디버그 메시지등 */
} E_PK;
extern char* E_PKars[];

typedef enum /* 보드 타입 정의 */
{
	E_PK_MODE_MEASURE = 0,
	E_PK_MODE_PHASE_CHECK,
	E_PK_MODE_SETUP,

	E_PK_MODE_COUNT
}E_PK_MODE;

#pragma pack(push, 1)
/* ############################# 기본, 상태정보 포함(절대 수정하면 안됨) */
typedef struct _PK_HEADERt {
    uint8  stx;
    uint16 length;
    uint8  opcode;
} PK_HEADERt;

typedef struct _PK_TAILt {
    uint16 crc;
} PK_TAILt;

/* ############################# EIS 관련 패킷 */
typedef struct _PK_SET_VALUE_F8t {
	uint8_t  kind;
	double   value;
} PK_SET_VALUE_F8t;

/* ############################# EIS 관련 패킷 */
typedef struct _PK_EIS_RAW_REQt {
	int8_t   ifreq;           /* 0:4KHz.... ~ xx:0.1Hz */
	int8_t   kind;            /* 0 전압, 1 전류 */
} PK_EIS_RAW_REQt;

typedef struct _PK_EIS_RAW_RESt {
	int8_t   ifreq;           /* 0:4KHz.... ~ xx:0.1Hz */
	int8_t   kind;            /* 0 전압, 1 전류 */
    uint16   data[1024];
} PK_EIS_RAW_RESt;

typedef struct _PK_EIS_MEASURE_REQt {
	int8_t    mode;          /* 0 - 측정 모드, 1 - 셋업 모드 */
	uint8_t   msr_count;     /* 측정 반복 1 ~ 255 */
	int8_t    freq_s;        /* 시작 주파수 idx> 0:4KHz.... ~ xx:0.1Hz */
	int8_t    freq_e;        /* 종료 주파수 idx> 0:4KHz.... ~ xx:0.1Hz */
	int8_t    skip_cycle;    /* 각 freq에 대한 측정 지연 cycle */
    uint32_t  skip_ms;       /* 각 freq에 대한 측정 지연 ms */
    uint32_t  start_wait;    /* 최초 전류 인가 후 시작 지연시간 */
} PK_EIS_MEASURE_REQt;

typedef struct _PK_EIS_MEASURE_BMS_REQt {
	uint16_t packvolt;       /* x 0.01 */
	float    temperature;    /* x 0.01 */
	uint16_t soc;            /* x 0.1 */
} PK_EIS_MEASURE_BMS_REQt;

typedef struct _PK_EIS_MEASURE_RESt {
    int16_t   status;        /* 응답시 사용 상태값 */
} PK_EIS_MEASURE_RESt;

typedef struct _PK_EIS_SEND_DATAt {
	uint8     num;             /*  */
	int8_t    ifreq;           /* 0:4KHz.... ~ xx:0.1Hz */
	uint32_t  ms;              /* [ms] */
	double    freq;            /* [Hz] */
	double    z_real;          /* [mOhm] */
	double    z_image;         /* [mOhm] */
	double    z_mag;           /* [mOhm] */
	double    z_phase;         /* [degree] */
	double    vdc;             /* [V] */
	double    temp;            /* [C] */
	double    temp_fet;        /* [C] fet */
	int8_t    mode;            /* 측정모드 */
	int16_t   status;          /*  */
} PK_EIS_SEND_DATAt;
typedef struct _PK_EIS_RSRCTt {
	uint8_t   approximation_s;
	uint8_t   approximation_e;
	double    rs;              /* [mOhm] */
	double    rct;             /* [mOhm] */
	double    cdl;             /* Cdl[F] */
	int8_t    mode;            /* 측정모드 */
	int16_t   status;
	double    soh;             /* 측정 soh 값 */
} PK_EIS_RSRCTt;

/* ############################# 업그레이드(절대 수정하면 안됨) */
typedef struct _PK_UPDATE_START_REQt {
    uint32 size_total;
} PK_UPDATE_START_REQt;

typedef struct _PK_UPDATE_START_RESt {
    uint32 size_total;
    uint8  status;  /* 준비됨: 0, 준비안됨 불가능: 1 */
} PK_UPDATE_START_RESt;

typedef struct _PK_UPDATE_DATA_REQt {
    uint32 size_total;
    uint32 size_send;
    uint16 size_data;
} PK_UPDATE_DATA_REQt;

typedef struct _PK_UPDATE_DATA_RESt {
    uint32 size_total;
    uint32 size_send;
} PK_UPDATE_DATA_RESt;

typedef struct _PK_UPDATE_END_REQt {
    uint32 size_total;
} PK_UPDATE_END_REQt;

typedef struct _PK_UPDATE_END_RESt {
    uint8  status;  /*  0 성공, 1 실패 */
} PK_UPDATE_END_RESt;

/* ############################# 버전정보(절대 수정하면 안됨) */
typedef struct _PK_PINGt {
    int16_t status;
} PK_PINGt;
typedef struct _PK_VERSIONt {
    uint16 version_hw;
    uint16 version_fw;
} PK_VERSIONt;
typedef struct _PK_RESETt {
    int16_t status;
} PK_RESETt;
#pragma pack(pop)

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
extern int32_t PK_Make(uint8* _buffer, uint8 _opcode, uint8* _data, int32_t _length);
