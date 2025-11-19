#include "printConfig.h"
#include "_appConfig.h"

/* ------------------------------------------------------------------------ 전역, 내부 변수 및 정의 (Global variable) */
/* #### uart debug 해당 포트로 맵핑 */
#include "../board/Uart.h"
extern RING_BUFFER*       gp_ringPC;
#define P_RING            gp_ringPC
#define UART_SEND(_P, _LEN)   UartPC_SendBuffer((uint8*)_P, _LEN)



/* ------------------------------------------------------------------------ 내부함수 선언, HW재정의 (IRQ 등....) */
#if ENABLE_USER_PRINTF
	#include <stdio.h>
	#include <stdarg.h>
	#include <string.h>
	extern void DEBUG_Print(char* _fmt, ... )
	{
		char buffer[2048];

		va_list args;
		va_start( args, _fmt );
		vsnprintf( buffer, sizeof(buffer)-1, _fmt, args );
		va_end( args );

		UART_SEND(buffer, strlen(buffer));
	}
#else
	int _write(int _file, char* _p, int _len)
	{
		(void)_file;

		UART_SEND(_p, _len);
		return _len;
	}
#endif

/* ------------------------------------------------------------------------ 함수 정의 (static, extern 생략하지 말것) */

/* ##### 디버깅 print 관련 (매니져 모드 등) */
extern void DUart_Clear(void) {
	RingBuffer_Clear(P_RING);
}
extern int DUart_GetChar(void) {
	if(P_RING->length > 0)
		return RingBuffer_Pop(P_RING);
	return -1;
}
extern int DUart_GetCharUpper(void) {
	if(P_RING->length > 0)
		return toupper(RingBuffer_Pop(P_RING));
	return -1;
}
extern bool DUart_IsRxChar(char _ch) {
	while(P_RING->length > 0)
	{
		if( RingBuffer_Pop(P_RING) == _ch )
			return true;
	}
	return false;
}
extern int DUart_WaitCharBlocking(void) {
	while( P_RING->length == 0 )
	{
		/* Delay_ms(1); */
	};
	return (char)RingBuffer_Pop(P_RING);
}
extern bool DUart_WaitGetString(char* _dst, uint16_t _length)
{
	char ch;
	uint16_t len = 0;
	RingBuffer_Clear(P_RING);

	while(true)
	{
		if(P_RING->length > 0)
		{
			ch = RingBuffer_Pop(P_RING);
			UART_SEND(&ch, 1);

			if( ch == '\r' )
			{
				_dst[len] = '\0';
				RingBuffer_Clear(P_RING);
				return true;
			}
			_dst[len++] = ch;

			if( len >= _length )
				return false;
		}
	}
}


/* ##### print 출력 관련 */
extern void Print_StringHex(uint8_t* _pdata, int _length, char* _label)
{
	if( _label != NULL ) {
		printlog("\t %s(%d): ", _label, _length);
	}
	for(int ii=0; ii<_length; ++ii)
	{
		printlog( "%02X ", _pdata[ii]);
	}
	printlog("%s", "\r\n");
}
extern void Print_StringHex16ea(uint8_t *_pdata, int _length, char* _label)
{
	if( _label != NULL ) {
		printlog("\t %s(%d): ", _label, _length);
	}
	for (int ii = 0; ii < _length; ++ii)
	{
		if (ii % 16 == 0) {
			printlog("\r\n %03d> ", ii / 16);
		}
		printlog("%02X ", _pdata[ii]);
	}
	printlog("%s", "\r\n");
}
extern void Print_StringChar(uint8_t* _pdata, int _length, char* _label)
{
	if( _label != NULL ) {
		printlog("\t %s(%d): ", _label, _length);
	}
	for(int ii=0; ii<_length; ++ii)
	{
		printlog( "%c", _pdata[ii]);
	}
	printlog("%s", "\r\n");
}
/* ------------------------------------------------------------------------ 디버깅 및 테스트 함수들 */

