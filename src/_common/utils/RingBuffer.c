#include "RingBuffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern RING_BUFFER* RingBuffer_Init(RING_BUFFER* _Ring, uint8_t* _Buffer, uint16_t _Size) {
    _Ring->BUFFER_SIZE = _Size;
    _Ring->buffer      = _Buffer;
    _Ring->read_idx    = 0;
    _Ring->length      = 0;

    return _Ring;
}

extern uint8_t RingBuffer_Pop(RING_BUFFER* _Ring) {
    uint8_t item = 0;

    if (_Ring->length) {
        /*   Get the first character from buffer. */
        item = _Ring->buffer[_Ring->read_idx];

        /*   Move index down and decrement length. */
        _Ring->read_idx = (_Ring->read_idx + 1) % _Ring->BUFFER_SIZE;
        _Ring->length--;
    }

    return item;
}

extern uint8_t RingBuffer_PopAt(RING_BUFFER* _Ring, uint16_t _Index) {
    /*   Return Character at index in Buffer. */
    return _Ring->buffer[(_Ring->read_idx + _Index) % _Ring->BUFFER_SIZE];
}

extern void RingBuffer_PopAtBuffer(RING_BUFFER* _Ring, uint8_t* _Buffer, uint16_t _Size) {
    uint16_t idx;
    for (idx = 0; idx < _Size; ++idx)
        _Buffer[idx] = _Ring->buffer[(_Ring->read_idx + idx) % _Ring->BUFFER_SIZE];
}

extern bool RingBuffer_Push(RING_BUFFER* _Ring, uint8_t _Item) {
    /* 최대값이면 하나 삭제한다. 꽉차있으면 오래된 것부터 삭제됨 */
    if (_Ring->length >= _Ring->BUFFER_SIZE) {
        _Ring->read_idx = (_Ring->read_idx + 1) % _Ring->BUFFER_SIZE;
        _Ring->length -= 1;
    }

    /*   Save data byte at end of buffer. */
    _Ring->buffer[(_Ring->read_idx + _Ring->length) % _Ring->BUFFER_SIZE] = _Item;
    /*   Increment the length. */
    _Ring->length++;

    return true;
}

extern void RingBuffer_PushAt(RING_BUFFER* _Ring, uint16_t _Index, uint8_t _Item) {
    _Ring->buffer[(_Ring->read_idx + _Index) % _Ring->BUFFER_SIZE] = _Item;
}

extern void RingBuffer_PushBuffer(RING_BUFFER* _Ring, uint8_t* _Buffer, uint16_t _Size) {
    uint16_t idx;
    for (idx = 0; idx < _Size; ++idx)
        RingBuffer_Push(_Ring, _Buffer[idx]);
}

extern void RingBuffer_PushString(RING_BUFFER* _Ring, const char* _String) {
    while (*_String != '\0') {
        RingBuffer_Push(_Ring, *_String);
        _String++;
    }
}

extern void RingBuffer_Remove(RING_BUFFER* _Ring, uint16_t _Size) {
    if (_Size == 0) return;

    /* Dump Number bytes from the front of the buffer are we dumping less than the entire buffer? */
    if (_Ring->length > _Size) {
        /* Move index down by numbytes and decrement length by numbytes. */
        _Ring->read_idx = (_Ring->read_idx + _Size) % _Ring->BUFFER_SIZE;
        _Ring->length -= _Size;
    } else {
        _Ring->length   = 0;  /*  Flush the whole Buffer. */
        _Ring->read_idx = 0;  /*  */
    }
}

extern void RingBuffer_Clear(RING_BUFFER* _Ring) {
    /*  Flush contents of the buffer. */
    _Ring->length   = 0;
    _Ring->read_idx = 0;
}

extern bool RingBuffer_CompareString(RING_BUFFER* _Ring, const char* _String) {
    int16_t len = strlen(_String);
    int16_t idx;

    if (_Ring->length >= len) {
        for (idx = 0; idx < len; ++idx) {
            if (_String[idx] != RingBuffer_PopAt(_Ring, idx))
                return false;
        }
        return true;
    }
    return false;
}
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
