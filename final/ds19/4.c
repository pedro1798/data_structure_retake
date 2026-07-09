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

void quickSort(element a[], int left, int right) {
    call++;
    printArr(n);
    printf(": %4d %4d\n", left, right);
    int pivot, i, j;
    element temp;
    if (left < right) {
        i = left; j = right + 1;
        pivot = a[left].key;
        do {
            do i++; while (a[i].key < pivot);
            do j--; while (a[j].key > pivot);
            if (i < j) SWAP(a[i], a[j], temp);
        } while (i < j);
        SWAP(a[left], a[j], temp);
        quickSort(a, left, j-1);
        quickSort(a, j+1, right);
    }
}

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
