/**
 * @file       Ring32Buffer.h
 * @brief      Ring uint32_t 형식 저장 링버퍼
 * @author     HDC
 * @note      
 * @date       2021.08.04
 * @change     2021.08.04 최초 생성
*/
#pragma once
#include "../my_type.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
typedef struct _RING32_BUFFER {
    uint16_t BUFFER_SIZE;        /*  링버퍼 사이즈 초기화 시 고정값 */
    uint32_t* buffer;            /*  저장버퍼 */
    volatile uint16_t read_idx;  /*  읽기 시작 위치 queue의 tail */
    uint16_t length;             /*  저장된 데이터 길이 */
} RING32_BUFFER;
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */

/* 링버퍼 초기화 */
extern RING32_BUFFER* Ring32Buffer_Init(RING32_BUFFER* _Ring, uint32_t* _Buffer, uint16_t _Size);
/* 기본적인 pop */
extern uint32_t Ring32Buffer_Pop(RING32_BUFFER* _Ring);
/* pop하지 않고 _Index 데이터 참조만 */
extern uint32_t Ring32Buffer_PopAt(RING32_BUFFER* _Ring, uint16_t _Index);
/* pop하지 않고 참조로 _Buffer를 채운다. index = 0 부터 가져온다. */
extern void Ring32Buffer_PopAtBuffer(RING32_BUFFER* _Ring, uint32_t* _Buffer, uint16_t _Size);

/* 기본적인 push */
extern bool Ring32Buffer_Push(RING32_BUFFER* _Ring, uint32_t _Item);
/* 버퍼를 push */
extern void Ring32Buffer_PushBuffer(RING32_BUFFER* _Ring, uint32_t* _Buffer, uint16_t _Size);

/* _Size 많큼 삭제 처리 */
extern void Ring32Buffer_Remove(RING32_BUFFER* _Ring, uint16_t _Size);
/* 전체 삭제 처리 */
extern void Ring32Buffer_Clear(RING32_BUFFER* _Ring);

extern bool Ring32Buffer_IsFull(RING32_BUFFER* _Ring);

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
