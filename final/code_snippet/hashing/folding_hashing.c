#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 1000 // 해시 테이블 크기 (결과값을 0 ~ 999로 제한)
#define CHUNK_SIZE 3    // 키를 3자리씩 끊어서 더함

// 문자열의 일부를 정수로 변환하는 보조 함수
int get_chunk_value(const char* str, int start, int length) {
    char temp[10] = {0}; // 0으로 안전하게 초기화
    strncpy(temp, str + start, length);
    return atoi(temp);
}

// 문자열을 거꾸로 뒤집어서 정수로 변환하는 보조 함수 (경계 접지용)
int get_reversed_chunk_value(const char* str, int start, int length) {
    char temp[10] = {0};
    strncpy(temp, str + start, length);
    
    // 문자열 뒤집기
    int left = 0;
    int right = strlen(temp) - 1;
    while (left < right) {
        char c = temp[left];
        temp[left] = temp[right];
        temp[right] = c;
        left++;
        right--;
    }
    return atoi(temp);
}

// 1. 이동 접지 (Shift Folding)
int shift_folding(const char* key) {
    int sum = 0;
    int len = strlen(key);

    for (int i = 0; i < len; i += CHUNK_SIZE) {
        // 남은 길이가 CHUNK_SIZE보다 작으면 그만큼만 자름
        int current_len = (i + CHUNK_SIZE <= len) ? CHUNK_SIZE : (len - i);
        int chunk_val = get_chunk_value(key, i, current_len);
        
        sum += chunk_val;
        printf(" + %d", chunk_val);
    }
    
    printf(" = %d\n", sum);
    return sum % TABLE_SIZE;
}

// 2. 경계 접지 (Boundary Folding)
int boundary_folding(const char* key) {
    int sum = 0;
    int len = strlen(key);
    int chunk_index = 0; // 몇 번째 조각인지 확인 (0, 1, 2...)

    for (int i = 0; i < len; i += CHUNK_SIZE) {
        int current_len = (i + CHUNK_SIZE <= len) ? CHUNK_SIZE : (len - i);
        int chunk_val;

        // 홀수 번째 조각(인덱스 0, 2, 4...)은 그대로, 짝수 번째(1, 3, 5...)는 뒤집어서!
        if (chunk_index % 2 == 0) {
            chunk_val = get_chunk_value(key, i, current_len);
            printf(" + %d (그대로)", chunk_val);
        } else {
            chunk_val = get_reversed_chunk_value(key, i, current_len);
            printf(" + %d (뒤집음)", chunk_val);
        }
        
        sum += chunk_val;
        chunk_index++;
    }

    printf(" = %d\n", sum);
    return sum % TABLE_SIZE;
}

int main() {
    system("chcp 65001"); // 윈도우 한글 깨짐 방지

    // 예시: 9자리 전화번호나 학번 같은 아주 긴 키
    const char* key = "123456789"; 
    
    printf("원본 키: %s\n", key);
    printf("끊어 읽는 크기: %d자리\n", CHUNK_SIZE);
    printf("해시 테이블 크기: %d\n\n", TABLE_SIZE);

    // 1. 이동 접지 테스트
    printf("=== 이동 접지 (Shift Folding) ===\n수식: ");
    int hash_shift = shift_folding(key);
    printf("최종 해시값 (sum %% %d): %d\n\n", TABLE_SIZE, hash_shift);

    // 2. 경계 접지 테스트
    printf("=== 경계 접지 (Boundary Folding) ===\n수식: ");
    int hash_boundary = boundary_folding(key);
    printf("최종 해시값 (sum %% %d): %d\n\n", TABLE_SIZE, hash_boundary);

    return 0;
}
