/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>
#define MAX_ELEMENT_SIZE 100
#define SWAP(a, b, t) {\
    (t) = (a);\
    (a) = (b);\
    (b) = (t);\
}

typedef struct element {
    int key;
} element;
element a[MAX_ELEMENT_SIZE];

int n = 0; 
int call = 0;

void printArr(int n) {
    for (int i = 1; i <= n; i++) {
        printf("%4d ", a[i].key);
    }
}

/* 
 * left, right 양 끝 포함 
 * if (left < right): 원소 2개 이상일 때 정렬 수행 
 */
void quickSort(element a[], int left, int right) {
    call++; /* 디버깅용 코드 */
    printArr(n);/* 디버깅용 코드 */
    printf(": %4d %4d\n", left, right);/* 디버깅용 코드 */

    int pivot, i, j;
    element temp;

    if (left < right) {
        i = left; j = right + 1; /* i는 맨 처음, j는 (맨 끝+1) */
        pivot = a[left].key; /* left를 pivot으로 */
        do {
            /* left부터 오른쪽으로 진행해 pivot보다 큰 값 만나면 멈춤
             * i = right+1이면 && 에서 이미 정지해 a[right(=i)+1] 접근 막음 */
            do i++; while (i <= right && a[i].key < pivot); 
            /* right부터 왼쪽으로 진행해 pivot보다 작은 값 만나면 멈춤
             * j가 left에 도착하면 pivot > pivot 으로 정지함 */
            do j--; while (a[j].key > pivot); 

            /* [left:i-1]: pivot보다 작음, [j+1:right]: pivot보다 큼 */
            if (i < j) SWAP(a[i], a[j], temp); 
        } while (i < j);  /* i >= j 면 종료. j는 분할 경계 */

        /* a[j]는 pivot보다 작거나 같은 값의 가장 오른쪽 원소a[left:j] */
        /* left와 j의 값을 스왑해 [0:j]의 원소 <= a[j], [j+1:-1] > a[j]  */
        SWAP(a[left], a[j], temp);

        /* 분할 정복 */
        quickSort(a, left, j-1);
        quickSort(a, j+1, right);
    }
}

/*
i가 right + 1이 되어도 전혀 상관없습니다. 그 이유는 다음과 같습니다.

1. i는 단순한 '오른쪽 방향 스캐너'입니다. i가 right + 1이 되었다는 것은, 
현재 부분 배열에서 피벗(pivot)이 최댓값이어서 i가 피벗보다 큰 값을 
찾지 못하고 배열의 오른쪽 끝을 통과해 버렸음을 의미합니다.

2. 안전한 루프 종료 (i < j)
i가 right + 1까지 갔다면, 반대편에서 탐색하는 j는 아무리 커도 
배열의 끝인 right 이하의 값을 가집니다.

따라서 if (i < j)와 바깥쪽의 while (i < j) 조건이 항상 거짓(False)이 됩니다. 
결과적으로 유효하지 않은 인덱스(right + 1)의 값이 SWAP되는 불상사 없이 
탐색 루프가 즉시, 그리고 안전하게 종료됩니다. 
*/

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open file.\n");
        exit(EXIT_FAILURE);
    }
    fscanf(fp, "%d", &n);
    for (int i = 1; i <= n; i++) {
        fscanf(fp, "%d", &a[i].key);
    }

    printf("<<<<<<<<<< Input List >>>>>>>>>>>\n");
    printArr(n);
    printf("\n");

    /* ui */
    printf("\nexecution of quick sort ...\n");
    for (int i = 1; i <= n; i++) 
        printf("[%2d] ", i);
    printf("[left right]\n");
    /* ui */

    quickSort(a, 1, n);

    printf("calls of quick sort: %d\n\n", call);

    printf("<<<<<<<<<< Sorted List >>>>>>>>>>>\n");
    printArr(n);
    printf("\n");

    fclose(fp);
    return 0;
}
