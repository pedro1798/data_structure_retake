/*
 * 2022117156 박상준 
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int arr[2][2][3] = {
        {{1, 2, 3}, {4, 5, 6}}, 
        {{7, 8, 9}, {10, 11, 12}}
    };

    int (*p)[2][3] = arr;

    printf("ary를 이용한 출력\n");

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 3; k++) {
                printf("%d ", arr[i][j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    printf("\np를 이용한 출력\n");
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 3; k++) {
                printf("%d ", *((*(*(p+i)+j)+k)));
            }
            printf("\n");
        }
        printf("\n");
    } 

    return 0;
}
