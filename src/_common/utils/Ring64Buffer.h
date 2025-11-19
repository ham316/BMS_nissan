/**
 * @file       Ring64Buffer.h
 * @brief      Ring uint64_t 형식 저장 링버퍼
 * @author     HDC
 * @note      
 * @date       2022.09.13
 * @change     2022.09.13 최초 생성
*/
#pragma once
#include "../my_type.h"

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
typedef struct _RING64_BUFFER {
    uint16_t BUFFER_SIZE;        /*  링버퍼 사이즈 초기화 시 고정값 */
    uint64_t* buffer;            /*  저장버퍼 */
    volatile uint16_t read_idx;  /*  읽기 시작 위치 queue의 tail */
    uint16_t length;             /*  저장된 데이터 길이 */
} RING64_BUFFER;
/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */

/* 링버퍼 초기화 */
extern RING64_BUFFER* Ring64Buffer_Init(RING64_BUFFER* _Ring, uint64_t* _Buffer, uint16_t _Size);
/* 기본적인 pop */
extern uint64_t Ring64Buffer_Pop(RING64_BUFFER* _Ring);
/* pop하지 않고 _Index 데이터 참조만 */
extern uint64_t Ring64Buffer_PopAt(RING64_BUFFER* _Ring, uint16_t _Index);
/* pop하지 않고 참조로 _Buffer를 채운다. index = 0 부터 가져온다. */
extern void Ring64Buffer_PopAtBuffer(RING64_BUFFER* _Ring, uint64_t* _Buffer, uint16_t _Size);

/* 기본적인 push */
extern bool Ring64Buffer_Push(RING64_BUFFER* _Ring, uint64_t _Item);
/* 버퍼를 push */
extern void Ring64Buffer_PushBuffer(RING64_BUFFER* _Ring, uint64_t* _Buffer, uint16_t _Size);

/* _Size 많큼 삭제 처리 */
extern void Ring64Buffer_Remove(RING64_BUFFER* _Ring, uint16_t _Size);
/* 전체 삭제 처리 */
extern void Ring64Buffer_Clear(RING64_BUFFER* _Ring);

extern bool Ring64Buffer_IsFull(RING64_BUFFER* _Ring);

/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
