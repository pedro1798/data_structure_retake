/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 4
int count = 0;

void add(int a[][MAX_SIZE], int b[][MAX_SIZE], 
         int c[][MAX_SIZE], int rows, int cols);

int main() {
    int a[3][4], b[3][4], c[3][4];

    FILE *fpA = fopen("a.txt", "r");
    FILE *fpB = fopen("b.txt", "r");

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            fscanf(fpA, "%d", &a[i][j]);
            fscanf(fpB, "%d", &b[i][j]);
        }
    }

    fclose(fpA);
    fclose(fpA);

    add(a, b, c, 3, 4);

    printf("step count: %d\n", count);
}

void add(int a[][MAX_SIZE], int b[][MAX_SIZE], 
         int c[][MAX_SIZE], int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            c[i][j] = a[i][j] + b[i][j];
            count += 2; // 내부 for loop(+1), c assign (+1)
        }
        count += 2; // 내부 for 탈출(+1), 외부 for loop(+1)
    }
    count ++; // 외부 for loop 탈출(+1)
}
