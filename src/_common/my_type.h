/**
 * @file       my_type.h
 * @brief      공통 타입 정의
 * @author     HDC
 * @note       호환이 잘 안될경우 기본 ANSI C type 사용할 것
 * @date       2024.04.09
 * @change
*/
#pragma once
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include "S32K324.h"
/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */

/* typedef signed char int8_t; */
/* typedef unsigned char uint8_t; */
/* typedef signed short int16_t; */
/* typedef unsigned short uint16_t; */
/* typedef signed int int32_t; */
/* typedef unsigned int uint32_t; */
/* typedef long long int64_t; */
/* typedef unsigned long long uint64_t; */
typedef unsigned char byte;

#ifndef NULL
    #define NULL        0
#endif

#ifndef TRUE
  #define TRUE        1
#endif
#ifndef FALSE
  #define FALSE       0
#endif
#ifndef true
    #define true        1
#endif
#ifndef false
    #define false       0
#endif

#ifndef ON
	#define ON 1
#endif
#ifndef OFF
	#define OFF 0
#endif
#ifndef ING       /* 체크 진행중 등 상태 의미 */
	#define ING 2
#endif

#ifndef SUCCESS
	#define SUCCESS 0
#endif
#ifndef FAIL
	#define FAIL 1
#endif

#ifndef HIGH
	#define HIGH 1
#endif
#ifndef LOW
	#define LOW 0
#endif

#ifndef WRITE
	#define WRITE 1
#endif
#ifndef READ
	#define READ 0
#endif

#ifndef UP
	#define UP 1
#endif
#ifndef DOWN
	#define DOWN 0
#endif

#ifndef PLUS
	#define PLUS 1
#endif
#ifndef MINUS
	#define MINUS 0
#endif

/* ###################### 형식 정의 ########################### */
typedef union {
    uint8_t buffer[4];
    float value;
} ByteToFloat;

#define MAX_LINE              360         /* 110 * 3 = 330 ([AT+DATA][115] : 30 30 30 ....), echo등 한라인의 최대값 설정 */
typedef struct _BUFFER
{
    uint8_t buffer[MAX_LINE];
    int16_t size;
}BUFFER;

/* # CCRAM 사용 type */
#define CCRAM  __attribute__((section(".ccmram")))

/* ###################### 가상 정의 ########################### */
#define iCALLBACK       /* CALLBACK  표시 */

/* ###################### 매크로 정의 ########################## */
/* #### 비트 연산: bit index */
#define BIT_HIGH(   reg, bit_idx)      ((reg)  |= (0x1 << (bit_idx)))
#define BIT_LOW(    reg, bit_idx)      ((reg)  &= ~(0x1 << (bit_idx)))
#define BIT_TOGGLE( reg, bit_idx)      ((reg)  ^= (0x1 << (bit_idx)))
#define BIT_GET(    reg, bit_idx)      (((reg) >> (bit_idx)) & 0x1)
#define BIT_IS_HIGH(reg, bit_idx)      (((reg) & (0x1 << (bit_idx))) != 0)
#define BIT_IS_LOW( reg, bit_idx)      (((reg) & (0x1 << (bit_idx))) == 0)
#define BIT_SET(    reg, bit_idx)      BIT_HIGH(reg, bit_idx)
#define BIT_CLEAR(  reg, bit_idx)      BIT_LOW( reg, bit_idx)
#define BIT_WRITE(  reg, bit_idx, val) (val ? BIT_SET(reg, bit_idx) : BIT_CLEAR(reg, bit_idx))  /* val 값 판단해서 high, low로 적용 */

/* #### 비트 연산: bit mask (2 ^ n => 1, 2, 4, 8 조합) */
#define BITS_HIGH(  reg, mask)         ((reg) |= (mask))
#define BITS_LOW(   reg, mask)         ((reg) &= ~(mask))
#define BITS_LOW_T( reg, mask, T)      ((reg) &= (T)(~(mask)))
#define BITS_TOGGLE(reg, mask)         ((reg) ^= (mask))
#define BITS_GET(   reg, mask)         ((reg) & (mask))
#define BITS_IS_HIGH_ALL(reg, mask)    (((reg) & (mask)) == (mask))       /* mask 전체 1 인지 */
#define BITS_IS_HIGH_ANY(reg, mask)    (((reg) & (mask)) != 0)            /* mask 하나라도 1 인지 */
#define BITS_IS_LOW_ALL( reg, mask)    (((reg) & (mask)) == 0)            /* mask 0 인지 */
#define BITS_IS_LOW_ANY( reg, mask)    (((reg) & (mask)) != (mask))       /* mask 하나라도 0 인지 */
#define BITS_SET(     reg, mask)       BITS_HIGH(reg, mask)
#define BITS_CLEAR(   reg, mask)       BITS_LOW( reg, mask)
#define BITS_CLEAR_T( reg, mask, T)    BITS_LOW_T( reg, mask, T)
#define BITS_WRITE(   reg, mask, val)  ((reg) = ((reg) & ~(mask)) | ((val) & (mask)))

/* #### 비트 에러 정의 1: ERROR, 0: NOMAL */
#define ERR_SET(    reg, bit_idx)      BIT_SET(    reg, bit_idx)
#define ERR_CLEAR(  reg, bit_idx)      BIT_CLEAR(  reg, bit_idx)
#define ERR_IS_ON(  reg, bit_idx)      BIT_IS_HIGH(reg, bit_idx)
#define ERR_IS_OFF( reg, bit_idx)      BIT_IS_LOW( reg, bit_idx)
#define ERRS_SET(   reg, mask)         BITS_SET(        reg, mask)
#define ERRS_CLEAR( reg, mask)         BITS_CLEAR(      reg, mask)
#define ERRS_IS_ON_ALL( reg, mask)     BITS_IS_HIGH_ALL(reg, mask)
#define ERRS_IS_ON_ANY( reg, mask)     BITS_IS_HIGH_ANY(reg, mask)
#define ERRS_IS_OFF_ALL(reg, mask)     BITS_IS_LOW_ALL( reg, mask)
#define ERRS_IS_OFF_ANY(reg, mask)     BITS_IS_LOW_ANY( reg, mask)

/* #### 아두이노 형식 비트 연산 */
#define lowByte(w)                     ((uint8_t) ((w) & 0xff))
#define highByte(w)                    ((uint8_t) ((w) >> 8))
#define bitRead(value, bit)            (((value) >> (bit)) & 0x01)
#define bitSet(value, bit)             ((value) |= (1UL << (bit)))
#define bitClear(value, bit)           ((value) &= ~(1UL << (bit)))
#define bitWrite(value, bit, bitvalue) (bitvalue ? bitSet(value, bit) : bitClear(value, bit))

/* #### 함수 정의 */
//#define MAX(v1, v2, v3, v4)                    ((v1 > v2) ? v1 : v2)  /* 최대값 */
#define MAX(v1, v2, v3, v4) \
    (((v1) > (v2)) ? ((v1) > (v3) ? ((v1) > (v4) ? (v1) : (v4)) : ((v3) > (v4) ? (v3) : (v4))) \
                   : ((v2) > (v3) ? ((v2) > (v4) ? (v2) : (v4)) : ((v3) > (v4) ? (v3) : (v4))))

//#define MIN(v1, v2, v3, v4)                    ((v1 < v2) ? v1 : v2)  /* 최소값 */
#define MIN(v1, v2, v3, v4) \
    (((v1) < (v2)) ? ((v1) < (v3) ? ((v1) < (v4) ? (v1) : (v4)) : ((v3) < (v4) ? (v3) : (v4))) \
                   : ((v2) < (v3) ? ((v2) < (v4) ? (v2) : (v4)) : ((v3) < (v4) ? (v3) : (v4))))

#define MAX_MIN_LIMIT(v, min, max)     if(v > max) v = max; if( v < min ) v = min;

#define SIZEOF_CSTR(s) (sizeof(s) - 1)  /* 상수에 해당하는 문자열의 길이를 리턴한다.('\0'은 제외됨), 배열 에서는 -1하면 안됨 */

#ifndef ARRAY_LEN
	#define ARRAY_LEN(x) (sizeof(x) / sizeof((x)[0]))
#endif

#define SWAP_INT(a, b)   \
    a ^= b;              \
    b ^= a;              \
    a ^= b;
#define SWAP(a, b, type) \
    do {                 \
        type temp;       \
        temp = a;        \
        a = b;           \
        b = temp;        \
    } while (0)
/* ## byte order swap */
#define BYTE_SWAP16(x)  ((uint16_t)((((x) & (uint16_t)0x00ffU) << 8) | (((x) & (uint16_t)0xff00U) >> 8)))

#define ROUND(f) (f + 0.5)  /* 반올림 define */

#define FLOAT_CHECK_ZERO_P4( fV )    if( fV < 0.0001f)   fV = 0.0001f;   /* 분모 0인 상황 1로 처리해줌. */
#define FLOAT_CHECK_ZERO_P5( fV )    if( fV < 0.00001f)  fV = 0.00001f;
#define FLOAT_CHECK_ZERO_P6( fV )    if( fV < 0.000001f) fV = 0.000001f;

/* #define TICK_AFTER(_now, _old) (((int32_t)(_now) - (int32_t)(_old)) > 0) */
#define TICK_COMPARE(_now, _old, _cmp) (((int32_t)(_now) - (int32_t)(_old)) >= (int32_t)_cmp)
