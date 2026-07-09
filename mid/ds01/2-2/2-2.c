/*
 * 2022117156 박상준 
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <iso646.h>
#include <stdio.h>
#include <stdlib.h>

#define SWAP(x, y, t) ((t) = (x), (x)=(y), (y)=(t))
#define COMPARE(x, y) (((x) < (y)) ? -1: ((x) == (y)) ? 0: 1)
#define MALLOC(p, s) \
    if (!((p) = malloc(s))) {\
        fprintf(stderr, "insufficient memory"); \
        exit(EXIT_FAILURE);\
    }

void sort(int arr[], int n);
int binsearch(int list[], int searchnum, int left, int right);

int main() {
    int n; int *arr;
    printf("Enter the number of numbers to generate: ");
    scanf("%d", &n);
    
    while (n > 100) {
        printf("100 이하의 수를 입력하세요");
        scanf("%d", &n);
    }

    MALLOC(arr, n * sizeof(int));

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
        printf("%d ", arr[i]);
    }

    sort(arr, n);
    
    printf("\n\nSorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n\nEnter the number to search: ");
    int tar;
    scanf("%d", &tar);

    int r = binsearch(arr, tar, 0, n);

    if (r != -1) 
        printf("\nThe search number is present in list[%d]\n", r);
    else 
        printf("\nThe search number is not present\n");

    return 0;
}

void sort(int arr[], int n) {
    int i, j, min, temp;
    
    for (i = 0; i < n-1; i++) {
        min = i;
        for (j = i+1; j < n; j++)
            if (arr[j] < arr[min])
                min = j;
        SWAP(arr[i], arr[min], temp);
    }
}

int binsearch(int list[], int searchnum, int left, int right) {
  int middle;
  if (left <= right) {
    middle = (left + right) / 2;
    switch (COMPARE(list[middle], searchnum)) {
        case -1: return binsearch(list, searchnum, middle+1, right);
        case 0: return middle;
        case 1: return binsearch(list, searchnum, left, middle-1);    
    }
  }
  return -1;
}
