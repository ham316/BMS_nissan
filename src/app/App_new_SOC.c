/*
 * App_new_SOC.c
 *
 *  Created on: 2024. 10. 16.
 *      Author: HANTA


#include <stdio.h>

// 배터리의 정격 용량(Ah) 및 초기 SOH
#define RATED_BATTERY_CAPACITY_AH 100.0  // 배터리의 정격 용량 (예: 100Ah)
#define SAMPLING_PERIOD_SEC 1            // 샘플링 주기 (초 단위)

// 초기 SOC 값 및 SOH 값 설정
float initial_soc = 0.8;  // 80%로 가정 (초기 충전 상태)
float battery_soh = 0.9;  // 90%로 가정 (배터리의 상태가 90%임을 의미)

// 함수: SOH를 고려한 배터리의 유효 용량 계산
float get_effective_capacity(float rated_capacity, float soh) {
    return rated_capacity * soh;
}

// 함수: SOH를 고려한 Coulomb Counting을 사용한 SOC 업데이트
float calculate_soc(float current, float previous_soc, float effective_capacity) {
    float delta_soc = (current * SAMPLING_PERIOD_SEC) / (effective_capacity * 3600);  // 전류 적산 계산
    float new_soc = previous_soc - delta_soc;  // 방전 시에는 SOC가 감소

    // SOC 값의 한계를 0%에서 100%로 제한
    if (new_soc > 1.0) {
        new_soc = 1.0;
    } else if (new_soc < 0.0) {
        new_soc = 0.0;
    }

    return new_soc;
}

int main(void) {
    float current = 5.0;  // 예: 방전 전류가 5A로 흐르고 있다고 가정
    float soc = initial_soc;

    // SOH를 고려한 유효 용량 계산
    float effective_capacity = get_effective_capacity(RATED_BATTERY_CAPACITY_AH, battery_soh);

    // SOC 계산 예제
    for (int i = 0; i < 10; i++) {
        soc = calculate_soc(current, soc, effective_capacity);
        printf("SOC after %d seconds: %.2f%%\n", (i + 1) * SAMPLING_PERIOD_SEC, soc * 100);
    }

    return 0;
}*/

