/**
 * @file       my_util.h
 * @brief      내부적으로 사용할 기본 util 함수들
 * @author     HDC
 * @note      
 * @date       2021.07.15
 * @change     2021.07.15 최초 생성
*/
#pragma once
#include "../my_type.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */

/* ######################################################################### string 관련 사용시 주의해서, 완전 파악후 주의해서 사용할것(길이등 알고 사용한다고 가정). */
extern char* Util_32toBinary(uint32_t _val);  /*  %b = 바이너리 스트링으로 변환 */
extern char* Util_16toBinary(uint16_t _val);
extern char* Util_8toBinary(uint8_t _val);

extern int16_t Util_FindIndex(const char* _src, const char* _cmp);
extern int32_t Util_FindIndexChar(uint8_t* _src, int32_t _length, uint8_t _ch);
extern int16_t Util_Trim(char* _src, int16_t _length);
extern int16_t Util_TrimRight(char* _src, int16_t _length);
extern void Util_TrimLeftBase(char* _src);  /* 길이 계산 알아서 하고 처리 없는 기본 Trim */
extern int16_t Util_TrimLeft(char* _src, int16_t _length);

/* ######################################################################### 변환 관련 함수 */
extern char Util_Uint2shex4(uint8_t _val);  /* 하위 4bit에 대한 char형 반환   0x0F -> 'F' */
extern void Util_Uint2shex8(uint8_t _val, char* _dst);
extern void Util_Uint2shex16(uint16_t _val, char* _dst);
extern uint8_t Util_Shex2uint8(const char* _src);
extern uint16_t Util_Shex2uint16(const char* _src);
extern uint32_t Util_Shex2uint32(const char* _src);
extern uint64_t Util_Shex2uint64(const char* _src);

extern uint8_t Util_dec2bcd(uint8_t _num);
extern uint8_t Util_bcd2dec(uint8_t _num);

extern uint16_t Util_ReverseByte16(uint16_t _src);
extern uint32_t Util_ReverseByte32(uint32_t _src);

/* ######################################################################### 변환 관련 - step별 반올림 함수 최소 0.001 까지 가능 */
/*  실수형 데이터의 단위에 따른 (ex> 0.12, 0.25) 반올림 인듯 하다 */
extern float Util_StepRoundFloat(float _val, float _step);

/* ######################################################################### 정렬 - 오름차순 */
/*  원본 데이터 정렬 */
extern void SortBubble_INT08(int8_t* _src, uint16_t _count);
extern void SortBubble_UINT08(uint8_t* _src, uint16_t _count);
extern void SortBubble_INT16(int16_t* _src, uint16_t _count);
extern void SortBubble_UINT16(uint16_t* _src, uint16_t _count);
extern void SortBubble_SINT32(int32_t* _src, uint16_t _count);
extern void SortBubble_UINT32(uint32_t* _src, uint16_t _count);
extern void SortBubble_FLOAT32(float* _src, uint16_t _count);
/* ######################################################################### 정렬 - 내림차순 */
extern void SortBubbleDown_FLOAT32(float* _src, uint16_t _count);

/*  다수개의 값에서 최대값과 최소값을 제외한 평균값 계산 */
extern int16_t Sort_ExclusiveAverageS16(int16_t _buffer[], int16_t _size, int16_t _sizeOut, bool _isRound);
extern uint16_t Sort_ExclusiveAverageU16(uint16_t _buffer[], int16_t _size, int16_t _sizeOut, bool _isRound);
extern int32_t Sort_ExclusiveAverageS32(int32_t _buffer[], int16_t _size, int16_t _sizeOut, bool _isRound);
extern float Sort_ExclusiveAverageFloat(float _buffer[], int16_t _size, int16_t _sizeOut);
/*  원본을 유지하면서 - 다수개의 값에서 최대값과 최소값을 제외한 평균값 계산 */
extern float SortCopy_ExclusiveAverageFloat(float _buffer[], int16_t _size, int16_t _sizeOut);

/* ######################################################################### 표준편차 */
extern float Util_DeviationFloat(float _average, float _arsData[], int32_t _size);
extern int16_t Util_DeviationS16(int16_t _average, int16_t _arsData[], int16_t _size);

/* ######################################################################### Max, Min */
extern uint32_t Uitl_FindMaxU32(uint32_t _arr[], int32_t _size);
extern uint32_t Uitl_FindMinU32(uint32_t _arr[], int32_t _size);
extern float Uitl_FindMaxF32(float _arr[], int32_t _size);
extern float Uitl_FindMinF32(float _arr[], int32_t _size);
extern uint8_t Uitl_FindMaxU8(uint8_t _arr[], int32_t _size);

/* ######################################################################### TIME 관련 */
typedef struct _DATE_TIMEt {
    uint16_t year;          /* [1970 ~ ] */
    uint8_t month;          /* [1,12] */
    uint8_t day;            /* [1,31] */
    uint8_t hour;           /* [0,23] */
    uint8_t min;            /* [0,59] */
    uint8_t sec;            /* [0,59] */
    volatile uint8_t lock;  /* 임시 접근 제한 flag, 유전 판단하에 사용 */
} DATE_TIMEt;

extern const uint8_t GDATE_DAYS[];        /* 달별 날짜 수 */
extern const char* GDATE_MONTH_STRING[];  /* 달별 약어 영문 스트링 */

extern void Util_TimeIncreaseSecond(DATE_TIMEt* _pdt);    /*  내부 시간 계산할 때 사용(1초씩 증가); */
extern void Util_TimeCalcDay(DATE_TIMEt* _pdt);           /*  달과 윤년 등 검사해서, day를 갱신해준다. */
extern char* Util_TimeGetString(DATE_TIMEt* _pdt);        /*  yyyymmddHHmmss 스트링 리턴 */
extern char* Util_TimeGetStringFormat(DATE_TIMEt* _pdt);  /*  yyyy-mm-dd HH:mm:ss 스트링 리턴 */
