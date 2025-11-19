#include "Ring64Buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */
extern RING64_BUFFER* Ring64Buffer_Init(RING64_BUFFER* _Ring, uint64_t* _Buffer, uint16_t _Size) {
    _Ring->BUFFER_SIZE = _Size;
    _Ring->buffer = _Buffer;
    _Ring->read_idx = 0;
    _Ring->length = 0;

    return _Ring;
}

extern uint64_t Ring64Buffer_Pop(RING64_BUFFER* _Ring) {
    uint64_t item = 0;

    if (_Ring->length) {
        /*   Get the first character from buffer. */
        item = _Ring->buffer[_Ring->read_idx];

        /*   Move index down and decrement length. */
        _Ring->read_idx = (_Ring->read_idx + 1) % _Ring->BUFFER_SIZE;
        _Ring->length--;
    }

    return item;
}

extern uint64_t Ring64Buffer_PopAt(RING64_BUFFER* _Ring, uint16_t _Index) {
    /*   Return Character at index in Buffer. */
    return _Ring->buffer[(_Ring->read_idx + _Index) % _Ring->BUFFER_SIZE];
}

extern void Ring64Buffer_PopAtBuffer(RING64_BUFFER* _Ring, uint64_t* _Buffer, uint16_t _Size) {
    uint16_t idx;
    for (idx = 0; idx < _Size; ++idx)
        _Buffer[idx] = _Ring->buffer[(_Ring->read_idx + idx) % _Ring->BUFFER_SIZE];
}

extern bool Ring64Buffer_Push(RING64_BUFFER* _Ring, uint64_t _Item) {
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

extern void Ring64Buffer_PushBuffer(RING64_BUFFER* _Ring, uint64_t* _Buffer, uint16_t _Size) {
    uint16_t idx;
    for (idx = 0; idx < _Size; ++idx)
        Ring64Buffer_Push(_Ring, _Buffer[idx]);
}

extern void Ring64Buffer_Remove(RING64_BUFFER* _Ring, uint16_t _Size) {
    /* Dump Number bytes from the front of the buffer are we dumping less than the entire buffer? */
    if (_Ring->length > _Size) {
        /* Move index down by numbytes and decrement length by numbytes. */
        _Ring->read_idx = (_Ring->read_idx + _Size) % _Ring->BUFFER_SIZE;
        _Ring->length -= _Size;
    } else {
        _Ring->length = 0;    /*  Flush the whole Buffer. */
        _Ring->read_idx = 0;  /*  */
    }
}

extern void Ring64Buffer_Clear(RING64_BUFFER* _Ring) {
    /*  Flush contents of the buffer. */
    _Ring->length = 0;
    _Ring->read_idx = 0;
}

extern bool Ring64Buffer_IsFull(RING64_BUFFER* _Ring) {
    if (_Ring->length >= _Ring->BUFFER_SIZE)
        return true;
    return false;
}

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
