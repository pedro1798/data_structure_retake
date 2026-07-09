/*
 * 2022117156 박상준 
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

int sumAry2D_f1( int ary[][3], int ROW, int COL ); // 배열 파라미터 (권장)
int sumAry2D_f2( int (*ary)[3], int ROW, int COL ); // 배열 포인터
int sumAry2D_f3( int ary[2][3], int ROW, int COL );

int main() {
    int ary2D[ ][3] = { {1, 2, 3}, {4, 5, 6}};
    int (*p)[3] = ary2D;

    printf("sumAry2D_f1() %d\n", sumAry2D_f1(ary2D, 2, 3));
    printf("sumAry2D_f2() %d\n", sumAry2D_f2(p, 2, 3));
    printf("sumAry2D_f3() %d\n", sumAry2D_f3(ary2D, 2, 3));

    return 0;
}

int sumAry2D_f1(int ary[][3], int ROW, int COL) {
    int sum = 0;

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            sum += ary[i][j];        
        }
    } 
    return sum;
}

int sumAry2D_f2(int (*ary)[3], int ROW, int COL) {
    int sum = 0;
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            sum += ary[i][j];        
        }
    } 
    return sum;
}

int sumAry2D_f3(int ary[2][3], int ROW, int COL) {
    int sum = 0;
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            sum += ary[i][j];        
        }
    } 
    return sum;
}
