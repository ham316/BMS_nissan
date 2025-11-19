/**
 * @file       Uart.h
 * @brief      시리얼 통신 관련
 * @author     HDC
 * @note
 * @date       2023.04.18 최초
 * @change
*/
#pragma once
#include "../_global.h"
#include "IntCtrl_Ip.h"
/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define UART_SEND_TIMEOUT   (16000 * 100)   //16000 = 약 1ms

/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
//############################################## PC 시리얼
#define UART_SIZE_PC  MAX_PACKET_SIZE //(2048+32)
extern RING_BUFFER*   gp_ringPC;

//############################################## Uart PC - Uart4(115200)
extern bool UartPC_Init(uint8 _inst);
#define UartPC_EnableInterrupt(void)     IntCtrl_Ip_EnableIrq(LPUART4_IRQn)
#define UartPC_DisableInterrupt(void)    IntCtrl_Ip_DisableIrq(LPUART4_IRQn)
extern uint16 UartPC_SendBuffer(uint8* _buffer, uint16 _length);
extern uint16 UartPC_SendString(char* _buffer);


//############################################## EIS 시리얼
#define UART_SIZE_EIS     2048
extern RING_BUFFER* gp_ringEIS;

//############################################## Uart EIS - Uart4(115200)
extern bool UartEIS_Init(uint8_t _inst);
#define UartEIS_EnableInterrupt(void)     IntCtrl_Ip_EnableIrq(LPUART6_IRQn)
#define UartEIS_DisableInterrupt(void)    IntCtrl_Ip_DisableIrq(LPUART6_IRQn)
extern uint16_t UartEIS_SendBuffer(uint8_t* _buffer, uint16_t _length);
extern uint16_t UartEIS_SendString(char* _buffer);


////#############################################################
///* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */
#ifdef PRINT_MANAGER
extern char MNG_Uart(void);
#endif
