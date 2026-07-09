/*
 * 2022117156 박상준 
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

#define MALLOC(p, s) \
    if (!((p) = malloc(s))) {\
        fprintf(stderr, "insufficient memory"); \
        exit(EXIT_FAILURE);\
    }

void sort(int arr[], int n);
int compare(int x, int y);
void swap(int *x, int *y); 
int binsearch(int[], int, int, int);

int main() {
    int n; int *arr;
    
    printf("Enter the number of numbers to generate: ");
    scanf("%d", &n);
    
    while (n > 100) {
        printf("100 이하의 수를 입력하세요\n");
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

    int tar;
    printf("\n\nEnter the number to search: ");
    scanf("%d", &tar);

    int r = binsearch(arr, tar, 0, n);
    
    if (r != -1)
       printf("\nThe search number is present in list[%d]\n", r);
    else 
       printf("The search number is not present\n");

    return 0;
}

void sort(int arr[], int n) {
    int i, j, min, temp;
    
    for (i = 0; i < n-1; i++) {
        min = i;
        for (j = i+1; j < n; j++)
            if (arr[j] < arr[min])
                min = j;
        swap(&arr[i], &arr[min]);
    }
}

int compare(int x, int y) {
    if (x < y) return -1;
    else if (x == y) return 0;
    else return 1;
}

void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

int binsearch(int arr[], int searchnum, 
              int left, int right) {
    int middle;
    while (left <= right) {
        middle = (left + right) / 2;
        switch(compare(arr[middle], searchnum)) {
            case -1: left = middle + 1;
                     break;
            case 0: return middle;
            case 1: right = middle - 1;
        }
    }

    return -1;
}
