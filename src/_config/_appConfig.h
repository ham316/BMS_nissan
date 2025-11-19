/**
 * @file       appConfig.h
 * @brief      설정사항등 설정
 * @author     HDC
 * @note
 * @date       2023.12.27
 * @change
 *
*/
#pragma once

/* ------------------------------------------------------------------------ 설정 및 기타 정의 (Macro or Structure definition) */
#define ENABLE_OS                      (0) /* FreeRTOS 사용 유무 */


#define MAX_PACKET_SIZE                 1024

#define DELAY_CAN_SEND_TIMEOUT          15 /* CAN 전송 실패 지연 */
#define DELAY_CAN_LOG_ENABLE               /* CAN 전송 실패 로그 활성 */




/* ------------------------------------------------------------------------ 노출 변수 및 노출 함수 선언 (Global Function) */
