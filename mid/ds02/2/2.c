/*
 * 2022117156 박상준 
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int a, b, c;
    int *arr[3] = {&a, &b, &c};  
    *arr[0] = 2;
    *arr[1] = 3;
    *arr[2] = 4;

    printf("포인터 배열의 배열요소를 이용한 a, b, c 출력\n");
    printf("a : %d, b : %d, c : %d", *arr[0], *arr[1], *arr[2]);

    return 0;
}

