#define _CRT_SECURE_NO_WARNINGS // VS 환경에서 fopen, fscanf 사용 시 경고 방지
#include <stdio.h>
#include <stdlib.h>

int main() {
    // 1. 파일 열기 (읽기 모드 "r")
    FILE *fp = fopen("input.txt", "r");
    
    // 파일 열기 실패 시 에러 처리
    if (fp == NULL) {
        printf("입력 파일을 찾을 수 없거나 열 수 없습니다.\n");
        return 1;
    }

    // 단어를 임시로 저장할 버퍼 (단어 하나의 최대 길이가 99자를 넘지 않는다고 가정)
    char word[100]; 
    int count = 0;

    // 2. 파일 끝(EOF)에 도달할 때까지 공백을 기준으로 단어를 하나씩 읽어옴
    printf("=== 파일 읽기 시작 ===\n");
    while (fscanf(fp, "%s", word) != EOF) {
        count++;
        printf("%d번째 단어: %s\n", count, word);
        
        // 읽어온 word 배열을 가지고 원하는 처리(저장, 비교 등)를 이곳에서 수행하면 됩니다.
    }
    printf("=== 파일 읽기 완료 (총 %d개 단어) ===\n", count);

    // 3. 파일 닫기 (메모리 누수 방지)
    fclose(fp);

    return 0;
}
