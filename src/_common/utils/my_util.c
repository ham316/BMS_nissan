#include "my_util.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
const char g_ASCII_LIST[] = "0123456789ABCDEF";

/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
static bool Util_IsWhiteChar(char _ch);
static uint8_t Util_Hex2digt(const char _ch);
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */

/* ######################################################################### string 관련 사용시 주의해서, 완전 파악후 주의해서 사용할것(길이등 알고 사용한다고 가정). */
extern char* Util_32toBinary(uint32_t _val) {
    static char buffer[33];
    int16_t ii;
    uint32_t mask = 0x80000000;

    buffer[0] = '\0';
    for (ii = 0; ii < 32; ++ii) {
        strcat(buffer, (_val & mask) ? "1" : "0");
        mask = mask >> 1;
    }
    return buffer;
}
extern char* Util_16toBinary(uint16_t _val) {
    static char buffer[17];
    int16_t ii;
    uint16_t mask = 0x8000;

    buffer[0] = '\0';
    for (ii = 0; ii < 16; ++ii) {
        strcat(buffer, (_val & mask) ? "1" : "0");
        mask = mask >> 1;
    }
    return buffer;
}
extern char* Util_8toBinary(uint8_t _val) {
    static char buffer[9];
    int16_t ii;
    uint8_t mask = 0x80;

    buffer[0] = '\0';
    for (ii = 0; ii < 8; ++ii) {
        strcat(buffer, (_val & mask) ? "1" : "0");
        mask = mask >> 1;
    }
    return buffer;
}
static bool Util_IsWhiteChar(char _ch) {
    /*  0x09 - horizontal tab */
    /*  0x0a - linefeed */
    /*  0x0b - vertical tab */
    /*  0x0c - form feed */
    /*  0x0d - carriage return */
    /*  0x20 - space */
    return _ch == 0x09 || _ch == 0x0a || _ch == 0x0b || _ch == 0x0c || _ch == 0x0d || _ch == 0x20;
}
extern int16_t Util_FindIndex(const char* _src, const char* _cmp) {
    char* ptr_f;
    if ((ptr_f = strstr(_src, _cmp)) != NULL) {
        return ptr_f - _src;
    }
    return -1;
}
extern int32_t Util_FindIndexChar(uint8_t* _src, int32_t _length, uint8_t _ch) {
    int32_t ii;
    for (ii = 0; ii < _length; ++ii) {
        if (*(_src + ii) == _ch)
            return ii;
    }
    return -1;
}
extern void Util_TrimLeftBase(char* _src) {
    int16_t idx = 0, len = strlen(_src);

    while (Util_IsWhiteChar(_src[idx])) {
        ++idx;
    }

    if (idx > 0) {
        memmove(_src, _src + idx, len - idx);
    }
}
extern int16_t Util_TrimLeft(char* _src, int16_t _length) {
    int16_t idx = 0;

    while (Util_IsWhiteChar(_src[idx])) {
        ++idx;
        if (idx >= _length) {
            _src[0] = '\0';
            return 0;
        }
    }

    if (idx > 0) {
        memmove(_src, _src + idx, _length - idx);
    }
    return _length - idx;
}
extern int16_t Util_TrimRight(char* _src, int16_t _length) {
    int16_t idx = _length - 1;

    while (Util_IsWhiteChar(_src[idx])) {
        --idx;
        if (idx < 0) {
            _src[0] = '\0';
            return 0;
        }
    }

    _src[idx + 1] = '\0';
    return idx + 1;
}
extern int16_t Util_Trim(char* _src, int16_t _length) {
    _length = Util_TrimRight(_src, _length);
    return Util_TrimLeft(_src, _length);
}
/* ######################################################################### 변환 관련 함수 */
static uint8_t Util_Hex2digt(char _ch) {
    /* 만약 소문자 이면 계산 편의 위해 대문자로 바꿔버림 */
    if (_ch >= 'a')
        _ch -= ('a' - 'A');

    if (_ch < 'A')
        return _ch - '0';
    else
        return _ch - 'A' + 10;
}
extern char Util_Uint2shex4(uint8_t _val) {
    return g_ASCII_LIST[_val & 0x0F];
}
extern void Util_Uint2shex8(uint8_t _val, char* _dst) {
    _dst[0] = g_ASCII_LIST[(_val >> 4) & 0x0F];
    _dst[1] = g_ASCII_LIST[(_val >> 0) & 0x0F];
}
extern void Util_Uint2shex16(uint16_t _val, char* _dst) {
    _dst[0] = g_ASCII_LIST[(_val >> 12) & 0x0F];
    _dst[1] = g_ASCII_LIST[(_val >> 8) & 0x0F];
    _dst[2] = g_ASCII_LIST[(_val >> 4) & 0x0F];
    _dst[3] = g_ASCII_LIST[(_val >> 0) & 0x0F];
}
extern uint8_t Util_Shex2uint8(const char* _src) {
    return (Util_Hex2digt(_src[0]) << 4) | Util_Hex2digt(_src[1]);
}
extern uint16_t Util_Shex2uint16(const char* _src) {
    return (Util_Hex2digt(_src[0]) << 12) | (Util_Hex2digt(_src[1]) << 8) | (Util_Hex2digt(_src[2]) << 4) | (Util_Hex2digt(_src[3]) << 0);
}
extern uint32_t Util_Shex2uint32(const char* _src) {
    return    (Util_Hex2digt(_src[0]) << 28) | (Util_Hex2digt(_src[1]) << 24)
    		| (Util_Hex2digt(_src[2]) << 20) | (Util_Hex2digt(_src[3]) << 16)
			| (Util_Hex2digt(_src[4]) << 12) | (Util_Hex2digt(_src[5]) << 8)
			| (Util_Hex2digt(_src[6]) << 4)  | (Util_Hex2digt(_src[7]) << 0);
}
extern uint64_t Util_Shex2uint64(const char* _src) {
	uint64_t v64;
	uint32_t v32;
	v32 =   (Util_Hex2digt(_src[0]) << 28) | (Util_Hex2digt(_src[1]) << 24)
			| (Util_Hex2digt(_src[2]) << 20) | (Util_Hex2digt(_src[3]) << 16)
			| (Util_Hex2digt(_src[4]) << 12) | (Util_Hex2digt(_src[5]) << 8)
			| (Util_Hex2digt(_src[6]) << 4)  | (Util_Hex2digt(_src[7]) << 0);
	v64 = v32;
	v64 <<= 32;

	v32 =   (Util_Hex2digt(_src[8]) << 28)  | (Util_Hex2digt(_src[9])  << 24)
			| (Util_Hex2digt(_src[10]) << 20) | (Util_Hex2digt(_src[11]) << 16)
			| (Util_Hex2digt(_src[12]) << 12) | (Util_Hex2digt(_src[13]) << 8)
			| (Util_Hex2digt(_src[14]) << 4)  | (Util_Hex2digt(_src[15]) << 0);
	v64 |= v32;
	return v64;
}

extern uint8_t Util_dec2bcd(uint8_t _num) {
    return ((_num / 10 * 16) + (_num % 10));
}
extern uint8_t Util_bcd2dec(uint8_t _num) {
    return ((_num / 16 * 10) + (_num % 16));
}
extern uint16_t Util_ReverseByte16(uint16_t _src) {
    /* cf> 포인터 연산 하지 말것. 읽는 방범이 틀려서 다른것 침범해서 건드림 */
    return ((_src & 0x00FF) << 8) | ((_src & 0xFF00) >> 8);
}
extern uint32_t Util_ReverseByte32(uint32_t _src) {
    /* cf> 포인터 연산 하지 말것. 이상 동작 할 수 있음 */
    uint32_t val;

    val = ((_src >> 0) & 0xFF);
    val <<= 8;
    val |= ((_src >> 8) & 0xFF);
    val <<= 8;
    val |= ((_src >> 16) & 0xFF);
    val <<= 8;
    val |= ((_src >> 24) & 0xFF);

    return val;
}

/* ######################################################################### 변환 관련 - step별 반올림 함수 최소 0.01 까지 가능 */
extern float Util_StepRoundFloat(float _val, float _step) {
    long l_step, l_value;
    float f_result, f_half;

    f_half = _step * 0.5000;
    l_step = (long)(_step * 10000.0);

    if (_val < -0.01)
        _val = _val - f_half;
    else if (_val > +0.01)
        _val = _val + f_half;

    l_value = (long)(_val * 10000.0);
    l_value -= l_value % l_step;  /*  round value */
    l_value -= l_value % 100;     /*  desert xx ==> desert 0.00xx */
    f_result = l_value;
    f_result /= 10000.0;
    return f_result;
}

/* ######################################################################### 정렬 - 오름차순 */
extern void SortBubble_INT08(int8_t* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] > _src[jj]) {
                SWAP_INT(_src[ii], _src[jj]);
            }
        }
    }
}
extern void SortBubble_UINT08(uint8_t* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] > _src[jj]) {
                SWAP_INT(_src[ii], _src[jj]);
            }
        }
    }
}
extern void SortBubble_INT16(int16_t* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] > _src[jj]) {
                SWAP_INT(_src[ii], _src[jj]);
            }
        }
    }
}
extern void SortBubble_UINT16(uint16_t* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] > _src[jj]) {
                SWAP_INT(_src[ii], _src[jj]);
            }
        }
    }
}
extern void SortBubble_SINT32(int32_t* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] > _src[jj]) {
                SWAP_INT(_src[ii], _src[jj]);
            }
        }
    }
}
extern void SortBubble_UINT32(uint32_t* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] > _src[jj]) {
                SWAP_INT(_src[ii], _src[jj]);
            }
        }
    }
}
extern void SortBubble_FLOAT32(float* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] > _src[jj]) {
                SWAP(_src[ii], _src[jj], float);
            }
        }
    }
}

/* ######################################################################### 정렬 - 내림차순 */
extern void SortBubbleDown_FLOAT32(float* _src, uint16_t _count) {
    int16_t ii, jj;

    for (ii = 0; ii < _count - 1; ++ii) {
        for (jj = ii + 1; jj < _count; ++jj) {
            if (_src[ii] < _src[jj]) {
                SWAP(_src[ii], _src[jj], float);
            }
        }
    }
}

extern int16_t Sort_ExclusiveAverageS16(int16_t _buffer[], int16_t _size, int16_t _sizeOut, bool _isRound) {
    int32_t ii, jj;
    int32_t sum;
    int32_t avg_count = _size - (_sizeOut * 2);

    if (avg_count <= 0)
        return 0;

    /* # 정렬 */
    for (ii = 0; ii < _size - 1; ++ii) {
        for (jj = ii + 1; jj < _size; ++jj) {
            if (_buffer[ii] > _buffer[jj]) {
                SWAP_INT(_buffer[ii], _buffer[jj]);
            }
        }
    }

    /* # 가운데 값 평균 */
    sum = 0;
    for (ii = _sizeOut; ii < _size - _sizeOut; ++ii)
        sum += _buffer[ii];

    return _isRound ? (int16_t)((sum / (float)avg_count) + 0.5f) : (int16_t)(sum / avg_count);
}
extern uint16_t Sort_ExclusiveAverageU16(uint16_t _buffer[], int16_t _size, int16_t _sizeOut, bool _isRound) {
    int32_t ii, jj;
    int32_t sum;
    int32_t avg_count = _size - (_sizeOut * 2);

    if (avg_count <= 0)
        return 0;

    /* # 정렬 */
    for (ii = 0; ii < _size - 1; ++ii) {
        for (jj = ii + 1; jj < _size; ++jj) {
            if (_buffer[ii] > _buffer[jj]) {
                SWAP_INT(_buffer[ii], _buffer[jj]);
            }
        }
    }

    /* # 가운데 값 평균 */
    sum = 0;
    for (ii = _sizeOut; ii < _size - _sizeOut; ++ii)
        sum += _buffer[ii];

    return _isRound ? (uint16_t)((sum / (float)avg_count) + 0.5f) : (uint16_t)(sum / avg_count);
}
extern int32_t Sort_ExclusiveAverageS32(int32_t _buffer[], int16_t _size, int16_t _sizeOut, bool _isRound) {
    int32_t ii, jj;
    int32_t sum;
    int32_t avg_count = _size - (_sizeOut * 2);

    if (avg_count <= 0)
        return 0;

    /* # 정렬 */
    for (ii = 0; ii < _size - 1; ++ii) {
        for (jj = ii + 1; jj < _size; ++jj) {
            if (_buffer[ii] > _buffer[jj]) {
                SWAP_INT(_buffer[ii], _buffer[jj]);
            }
        }
    }

    /* # 가운데 값 평균 */
    sum = 0;
    for (ii = _sizeOut; ii < _size - _sizeOut; ++ii)
        sum += _buffer[ii];

    return _isRound ? (int32_t)((sum / (float)avg_count) + 0.5f) : (int32_t)(sum / avg_count);
}
extern float Sort_ExclusiveAverageFloat(float _buffer[], int16_t _size, int16_t _sizeOut) {
    int32_t ii, jj;
    int32_t avg_count = _size - (_sizeOut * 2);
    float sum;

    if (avg_count <= 0)
        return 0.0;

    /* # 정렬 */
    for (ii = 0; ii < _size - 1; ++ii) {
        for (jj = ii + 1; jj < _size; ++jj) {
            if (_buffer[ii] > _buffer[jj]) {
                SWAP(_buffer[ii], _buffer[jj], float);
            }
        }
    }

    /* # 가운데값 평균 */
    sum = 0.0;
    for (ii = _sizeOut; ii < _size - _sizeOut; ++ii)
        sum += _buffer[ii];

    return (float)(sum / avg_count);
}
extern float SortCopy_ExclusiveAverageFloat(float _buffer[], int16_t _size, int16_t _sizeOut) {
    int32_t ii, jj;
    int32_t avg_count = _size - (_sizeOut * 2);
    float sum;
    float data[50];  /* cf> Max size is 50 */

    if (avg_count <= 0)
        return 0.0;

    memcpy(data, _buffer, _size * sizeof(float));

    /* # 정렬 */
    for (ii = 0; ii < _size - 1; ++ii) {
        for (jj = ii + 1; jj < _size; ++jj) {
            if (data[ii] > data[jj]) {
                SWAP(data[ii], data[jj], float);
            }
        }
    }

    /* # 가운데 값 평균 */
    sum = 0.0;
    for (ii = _sizeOut; ii < _size - _sizeOut; ++ii)
        sum += data[ii];

    return (float)(sum / avg_count);
}

/* ######################################################################### 표준편차 */
extern float Util_DeviationFloat(float _average, float _arsData[], int32_t _size) {
    int32_t ii;
    float temp, deviation = 0.0;

    for (ii = 0; ii < _size; ++ii) {
        temp = _average - _arsData[ii];
        deviation += (temp * temp);
    }
    deviation /= (float)_size;
    deviation = (float)sqrt(deviation);

    return deviation;
}
extern int16_t Util_DeviationS16(int16_t _average, int16_t _arsData[], int16_t _size) {
    int32_t ii;
    float temp, deviation = 0.0;

    for (ii = 0; ii < _size; ++ii) {
        temp = _average - _arsData[ii];
        deviation += (temp * temp);
    }
    deviation /= (float)_size;
    deviation = (float)sqrt(deviation);

    return (int16_t)deviation;
}


/* ######################################################################### Max, Min */
extern uint32_t Uitl_FindMaxU32(uint32_t _arr[], int32_t _size) {
	uint32_t max = _arr[0];
	for (int32_t ii = 1; ii < _size; ++ii) {
		if (_arr[ii] > max)
			max = _arr[ii];
	}
	return max;
}
extern uint32_t Uitl_FindMinU32(uint32_t _arr[], int32_t _size) {
	uint32_t min = _arr[0];
	for (int32_t ii = 1; ii < _size; ++ii) {
		if (_arr[ii] < min)
			min = _arr[ii];
	}
	return min;
}
extern float Uitl_FindMaxF32(float _arr[], int32_t _size) {
	float max = _arr[0];
	for (int32_t ii = 1; ii < _size; ++ii) {
		if (_arr[ii] > max)
			max = _arr[ii];
	}
	return max;
}
extern float Uitl_FindMinF32(float _arr[], int32_t _size) {
	float min = _arr[0];
	for (int32_t ii = 1; ii < _size; ++ii) {
		if (_arr[ii] < min)
			min = _arr[ii];
	}
	return min;
}
extern uint8_t Uitl_FindMaxU8(uint8_t _arr[], int32_t _size) {
	uint8_t max = _arr[0];
	for (int32_t ii = 1; ii < _size; ++ii) {
		if (_arr[ii] > max)
			max = _arr[ii];
	}
	return max;
}

/* ######################################################################### TIME 관련 */
/*                                        1월   2월 ....                                 12월 */
const uint8_t GDATE_DAYS[]       = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const char* GDATE_MONTH_STRING[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};

extern void Util_TimeIncreaseSecond(DATE_TIMEt* _pdt)  /*  내부 시간 계산할 때 사용(1초씩 증가) */
{
    /* 윤년 계산    => year % 4 == 0 윤년인데 이중에서 % 100 == 0은 윤년아님 */
    /* 2월이 29일임 => year % 400 == 0 무조건 윤년 */

    _pdt->lock = ON;

    _pdt->sec += 1;
    if (_pdt->sec >= 60) {
        _pdt->sec = 0;
        _pdt->min++;

        if (_pdt->min >= 60) {
            _pdt->min = 0;
            _pdt->hour++;

            if (_pdt->hour >= 24) {
                _pdt->hour = 0;
                _pdt->day++;

                if (_pdt->month == 2  /* 2월이면 윤년 검사 */
                    && ((_pdt->year % 4 == 0 && _pdt->year % 100 != 0) || (_pdt->year % 400 == 0))) {
                    /* 윤년 */
                    if (_pdt->day > 29)  /* 29 = days[_dt->month] + 1 */
                    {
                        _pdt->day = 1;
                        _pdt->month++;
                    }
                } else {
                    /* 일반 */
                    if (_pdt->day > GDATE_DAYS[_pdt->month]) {
                        _pdt->day = 1;
                        _pdt->month++;
                    }
                }

                if (_pdt->month > 12) {
                    _pdt->month = 1;
                    _pdt->year++;
                }
            }  /* if (_pdt->hour >= 24) */
        }      /* if (_pdt->min >= 60) */
    }          /* if (_pdt->sec >= 60) */

    _pdt->lock = OFF;
}

extern void Util_TimeCalcDay(DATE_TIMEt* _pdt)  /*  달과 윤년 등 검사해서, day를 갱신해준다. */
{
    if (_pdt->day > GDATE_DAYS[_pdt->month]) {
        _pdt->day = GDATE_DAYS[_pdt->month];

        if (_pdt->month == 2  /* 2월이면 윤년 검사 */
            && ((_pdt->year % 4 == 0 && _pdt->year % 100 != 0) || (_pdt->year % 400 == 0))) {
            _pdt->day += 1;
        }
    }
}
extern char* Util_TimeGetString(DATE_TIMEt* _pdt)  /*  yyyymmddHHmmss 스트링 리턴 */
{
    static char buffer[15];
    sprintf(buffer, "%04u%02u%02u%02u%02u%02u", _pdt->year, _pdt->month, _pdt->day, _pdt->hour, _pdt->min, _pdt->sec);
    return buffer;
}
extern char* Util_TimeGetStringFormat(DATE_TIMEt* _pdt)  /*  yyyy-mm-dd HH:mm:ss 스트링 리턴 */
{
    static char buffer[20];
    sprintf(buffer, "%04u-%02u-%02u %02u:%02u:%02u", _pdt->year, _pdt->month, _pdt->day, _pdt->hour, _pdt->min, _pdt->sec);
    return buffer;
}
