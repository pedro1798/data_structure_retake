#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int hoare_partition(int arr[], int low, int high) {
    int pivot = arr[low];  // 첫 번째 원소를 피벗으로 선택
    int i = low - 1;
    int j = high + 1;

    while (1) {
        do {
            i++;
        } while (arr[i] < pivot);

        do {
            j--;
        } while (arr[j] > pivot);

        if (i >= j) {
            return j;  // 분할점 반환 (피벗의 최종 위치가 아님에 주의)
        }

        swap(&arr[i], &arr[j]);
    }
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int p = hoare_partition(arr, low, high);
        quicksort(arr, low, p);       // Hoare는 [low, p], [p+1, high]로 분할
        quicksort(arr, p + 1, high);
    }
}

int main(void) {
    int arr[] = {9, 3, 7, 1, 8, 2, 5, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    quicksort(arr, 0, n - 1);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
