#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>  // 문자열 기본 함수 (strcpy, strcmp, strlen 등)
#include <stdlib.h>  // 형변환 함수 (atoi, strtol 등)
#include <ctype.h>   // 문자 판별/변환 함수 (toupper, isdigit 등)

int main() {
    char str1[100] = "Hello";
    char str2[] = "World";
    char buffer[100];

    printf("=== 1. 기초 연산 (길이, 복사, 연결) ===\n");
    printf("길이 (strlen): %zu\n", strlen(str1)); // 5 (널문자 제외)
    
    strcpy(buffer, str1); // buffer에 "Hello" 복사
    printf("복사 (strcpy): %s\n", buffer);
    
    strcat(buffer, " ");  // buffer 뒤에 공백 연결
    strcat(buffer, str2); // buffer 뒤에 "World" 연결
    printf("연결 (strcat): %s\n\n", buffer); // "Hello World"


    printf("=== 2. 비교 연산 (strcmp, strncmp) ===\n");
    // strcmp는 같으면 0, 왼쪽이 사전순으로 앞서면 음수, 뒤면 양수 반환
    if (strcmp("apple", "banana") < 0) {
        printf("strcmp: apple이 banana보다 사전순으로 앞에 옵니다.\n");
    }
    if (strncmp("apple", "application", 3) == 0) {
        printf("strncmp: 앞 3글자(app)가 일치합니다.\n\n");
    }


    printf("=== 3. 탐색 연산 (strchr, strstr) ===\n");
    char text[] = "exam programming test";
    
    char *ch_ptr = strchr(text, 'p'); // 'p' 문자 찾기
    if (ch_ptr != NULL) printf("strchr (문자 찾기): %s\n", ch_ptr); // "programming test"
    
    char *str_ptr = strstr(text, "gram"); // "gram" 단어 찾기
    if (str_ptr != NULL) printf("strstr (단어 찾기): %s\n\n", str_ptr); // "gramming test"


    printf("=== 4. 토큰 자르기 (strtok) ===\n");
    // 주의: strtok은 원본 문자열을 훼손(\0 삽입)하므로 복사본 사용 권장
    char csv_data[] = "100,200,300"; 
    char *token = strtok(csv_data, ","); // 첫 번째 자르기
    while (token != NULL) {
        printf("strtok 추출: %s\n", token);
        token = strtok(NULL, ","); // 두 번째부터는 NULL을 넣어야 이어서 자름
    }
    printf("\n");


    printf("=== 5. 문자열 조립과 추출 (sprintf, sscanf) ===\n");
    char info[50];
    int score = 95;
    
    // sprintf: 변수들을 조합해서 하나의 문자열로 만듦
    sprintf(info, "Score:%d, Grade:%c", score, 'A');
    printf("sprintf (조립): %s\n", info);
    
    // sscanf: 문자열 안에서 특정 패턴의 데이터를 뽑아냄
    int parsed_score;
    char parsed_grade;
    sscanf(info, "Score:%d, Grade:%c", &parsed_score, &parsed_grade);
    printf("sscanf (추출): 점수=%d, 등급=%c\n\n", parsed_score, parsed_grade);


    printf("=== 6. 형변환 (atoi, strtol) ===\n");
    char num_str[] = "2026년도";
    
    // atoi: 간편하지만 에러 처리나 진법 변환 불가
    printf("atoi (정수 변환): %d\n", atoi("42")); 
    
    // strtol: 문자열이 섞여 있어도 숫자만 안전하게 추출 (10은 10진수 의미)
    char *end;
    long year = strtol(num_str, &end, 10);
    printf("strtol (안전한 변환): 추출한 숫자=%ld, 남은 문자열=%s\n\n", year, end);


    printf("=== 7. 메모리 초기화 (memset) ===\n");
    char dirty_buffer[20] = "garbage_data_123";
    // 배열 전체를 0(널 문자)으로 덮어씌워 깨끗하게 초기화
    memset(dirty_buffer, 0, sizeof(dirty_buffer)); 
    printf("memset 후 문자열 길이: %zu\n", strlen(dirty_buffer));

    return 0;
}
