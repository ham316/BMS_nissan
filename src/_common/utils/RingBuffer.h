/**
 * @file       RingBuffer.h
 * @brief      RingBuffer 관련
 * @author     HDC
 * @note      
 * @date       2021.07.15
 * @change     2021.07.15 최초 생성
*/
#pragma once
#include "../my_type.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
typedef struct _RING_BUFFER {
    uint16_t BUFFER_SIZE;        /*  링버퍼 사이즈 초기화 시 고정값 */
    uint8_t* buffer;             /*  저장버퍼 */
    volatile uint16_t read_idx;  /*  읽기 시작 위치 queue의 tail */
    uint16_t length;             /*  저장된 데이터 길이 */
} RING_BUFFER;
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */

/* 링버퍼 초기화 */
extern RING_BUFFER* RingBuffer_Init(RING_BUFFER* _Ring, uint8_t* _Buffer, uint16_t _Size);
/* 기본적인 pop */
extern uint8_t RingBuffer_Pop(RING_BUFFER* _Ring);
/* pop하지 않고 _Index 데이터 참조만 */
extern uint8_t RingBuffer_PopAt(RING_BUFFER* _Ring, uint16_t _Index);
/* pop하지 않고 참조로 _Buffer를 채운다. index = 0 부터 가져온다. */
extern void RingBuffer_PopAtBuffer(RING_BUFFER* _Ring, uint8_t* _Buffer, uint16_t _Size);

/* 기본적인 push */
extern bool RingBuffer_Push(RING_BUFFER* _Ring, uint8_t _Item);
/* _Index 의 값만 변경 */
extern void RingBuffer_PushAt(RING_BUFFER* _Ring, uint16_t _Index, uint8_t _Item);
/* 버퍼를 push */
extern void RingBuffer_PushBuffer(RING_BUFFER* _Ring, uint8_t* _Buffer, uint16_t _Size);
/* 문자열을 push */
extern void RingBuffer_PushString(RING_BUFFER* _Ring, const char* _String);

/* _Size 많큼 삭제 처리 */
extern void RingBuffer_Remove(RING_BUFFER* _Ring, uint16_t _Size);
/* 전체 삭제 처리 */
extern void RingBuffer_Clear(RING_BUFFER* _Ring);
/* '\0'으로 끝나는 문자열을 비교하여 같으면 TRUE 반환 */
extern bool RingBuffer_CompareString(RING_BUFFER* _Ring, const char* _String);

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
