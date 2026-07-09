/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>
#define COLS 3
void input2dArray(int ary[][COLS], int rows, int cols); // 사용자 데이터 입력
void print2dArray(int ary[][COLS], int rows, int cols); // 행렬 출력
void add(int a[][COLS], int b[][COLS], int c[][COLS], int rows, int cols);


int main() {
    int a[2][COLS]; int b[2][COLS]; int c[2][COLS];

    printf("intput data for 2 x 3 matrix A >> ");
    input2dArray(a, 2, COLS);

    printf("intput data for 2 x 3 matrix B >> ");
    input2dArray(b, 2, COLS);
    
    printf("\nmatrix A\n");
    print2dArray(a, 2, COLS);

    printf("\nmatrix B\n");
    print2dArray(b, 2, COLS);
    
    add(a, b, c, 2, COLS);

    printf("\nmatrix C\n");
    print2dArray(c, 2, COLS);

    return 0;
}

void input2dArray(int ary[][COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &ary[i][j]);
        }
    }
}

void print2dArray(int ary[][COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) 
            printf("%d ", ary[i][j]);
        printf("\n");
    }
}

void add(int a[][COLS], int b[][COLS], int c[][COLS], int rows, int cols) {
    int i, j;
    for( i = 0; i < rows; i++)
        for(j = 0; j < cols; j++)
            c[i][j] = a[i][j] + b[i][j];
}
