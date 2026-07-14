#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIVISION_TABLE_SIZE 13 // 나눗셈법용 테이블 크기 (충돌을 줄이기 위해 소수 사용)
#define EXTRACT_DIGITS 3       // 중간제곱법에서 추출할 자릿수 (예: 3자리면 0~999)

// --- 1. 나눗셈법 (Division Method) ---
// 공식: h(k) = k % M
// 핵심: M은 테이블의 크기이며, 충돌을 최소화하기 위해 '2의 거듭제곱과 거리가 먼 소수(Prime Number)'를 사용하는 것이 원칙입니다.
int division_hashing(int key) {
    int hash_value = key % DIVISION_TABLE_SIZE;
    printf("[나눗셈법] Key: %d -> 연산: %d %% %d -> Hash: %d\n", 
            key, key, DIVISION_TABLE_SIZE, hash_value);
    return hash_value;
}


// --- 2. 중간제곱법 (Mid-square Method) ---
// 공식: h(k) = k^2 의 중간 r자리
// 핵심 1: 제곱 연산 시 자료형 범위를 초과(Overflow)할 수 있으므로 반드시 long long을 사용해야 합니다.
// 핵심 2: 숫자의 중간을 잘라내는 작업은 문자열(String)로 변환해서 처리하는 것이 가장 정확하고 직관적입니다.
int mid_square_hashing(long long key) {
    // 1. 키를 제곱함 (자료형 주의)
    long long squared = key * key;
    
    // 2. 숫자를 문자열로 변환
    char str[50];
    sprintf(str, "%lld", squared);
    int len = strlen(str);

    // 3. 중간 위치 계산
    // 전체 길이에서 추출할 길이를 뺀 후 2로 나누면 정확히 가운데 시작 인덱스가 나옴
    int start_idx = (len - EXTRACT_DIGITS) / 2;
    
    // 제곱한 숫자의 길이가 추출할 자릿수보다 짧은 경우의 예외 처리 (앞에서부터 추출)
    if (start_idx < 0) {
        start_idx = 0;
    }

    // 4. 중간 부분만 잘라내기
    char mid_str[10] = {0}; // 0으로 초기화
    strncpy(mid_str, str + start_idx, EXTRACT_DIGITS);

    // 5. 다시 정수로 변환
    int hash_value = atoi(mid_str);
    
    printf("[중간제곱법] Key: %lld -> 제곱: %lld -> 중간 %d자리 추출: \"%s\" -> Hash: %d\n", 
            key, squared, EXTRACT_DIGITS, mid_str, hash_value);
            
    return hash_value;
}


// --- 메인 테스트 드라이버 ---
int main() {
    system("chcp 65001"); // 윈도우 한글 깨짐 방지

    printf("=== 1. 나눗셈법 (Division Method) ===\n");
    printf("사용된 소수(M): %d\n", DIVISION_TABLE_SIZE);
    division_hashing(25);
    division_hashing(42);
    division_hashing(13); // 13 % 13 = 0 (해시값이 0이 될 수도 있음)
    printf("\n");

    printf("=== 2. 중간제곱법 (Mid-square Method) ===\n");
    printf("추출할 자릿수: %d\n", EXTRACT_DIGITS);
    mid_square_hashing(3121); // 3121^2 = 9740641 -> 가운데 3자리 '406'
    mid_square_hashing(4567); // 4567^2 = 20857489 -> 가운데 3자리 '857'
    mid_square_hashing(12);   // 12^2 = 144 -> 전체 길이가 짧은 예외 케이스 처리

    return 0;
}
