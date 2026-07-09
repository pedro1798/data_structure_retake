/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>
#define MALLOC(p,s)\
    if (!((p) = malloc(s))) {\
    	fprintf(stderr, "Insufficient memory.");\
        exit(EXIT_FAILURE);\
    }
    
void inputMatrix(int **ary, int rows, int cols); // 사용자 데이터 입력
void printMatrix(int **ary, int rows, int cols); // 행렬 출력
void addMatrix(int **a, int **b, int **c, int rows, int cols);
int** make2dArray(int rows, int cols);
void free2dArray(int **ary, int rows);

int main() {
    int row = 0; int col = 0;
    printf("Enter row size and column size (ex) 2 3 >> ");
    scanf("%d %d", &row, &col);

    int **a = make2dArray(row , col);
    int **b = make2dArray(row , col);
    int **c = make2dArray(row , col);

    printf("input data for 2 x 3 matrix A >> ");
    inputMatrix(a, row, col);

    printf("input data for 2 x 3 matrix B >> ");
    inputMatrix(b, row, col);

    printf("\nmatrix A\n");
    printMatrix(a, row, col);

    printf("\nmatrix B\n");
    printMatrix(b, row, col);

    addMatrix(a, b, c, row, col);
    
    printf("\nmatrix C\n");
    printMatrix(c, row, col);

    free2dArray(a, row);
    free2dArray(b, row);
    free2dArray(c, row);

    printf("\n2d array - free!!!\n");
    return 0;
}

// 동적 할당으로 2차원 배열 생성하기
int** make2dArray(int rows, int cols) {
    int **ary, i;
    MALLOC(ary, rows * sizeof( *ary)); 

    for( i = 0; i < rows; i++)
        MALLOC(ary[i], cols * sizeof( **ary));

    return ary;
}

// 동적 할당 배열을 사용한 행렬 덧셈
void addMatrix(int **a, int **b, int **c, int rows, int cols) {
    int i, j;

    for( i = 0; i < rows; i++)
        for(j = 0; j < cols; j++)
            c[i][j] = a[i][j] + b[i][j];
}

void inputMatrix(int **ary, int row, int col) { 
    for (int i = 0; i < row; i++) 
        for (int j = 0; j < col; j++)
            scanf("%d", &ary[i][j]);
}

void printMatrix(int **ary, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++)
            printf("%d ", ary[i][j]);
        printf("\n");
    }
}

void free2dArray(int **ary, int rows) {
    for (int i = 0; i < rows; i++)
        free(ary[i]);
    free(ary);
}
