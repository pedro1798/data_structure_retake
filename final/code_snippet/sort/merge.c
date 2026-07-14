#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
// 병합 과정에서 정렬된 데이터를 잠시 담아둘 전역 임시 배열
// (실무에서는 매번 동적 할당하면 느려지므로, 보통 메인에서 한 번만 할당해서 포인터로 넘겨줍니다.)
int sorted[MAX_SIZE]; 

// --- 1. 병합 함수 (Merge) ---
// 두 개의 정렬된 부분 배열을 하나의 정렬된 배열로 합치는 핵심 로직
void merge(int arr[], int left, int mid, int right) {
    int i = left;      // 왼쪽 부분 배열의 시작 인덱스
    int j = mid + 1;   // 오른쪽 부분 배열의 시작 인덱스
    int k = left;      // 임시 배열(sorted)의 인덱스

    // 1단계: 양쪽 배열을 비교하며 작은 값을 임시 배열에 차례대로 채워 넣음
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            sorted[k++] = arr[i++];
        } else {
            sorted[k++] = arr[j++];
        }
    }

    // 2단계: 어느 한쪽 배열이 먼저 끝났을 경우, 남은 나머지 배열의 값들을 일괄 복사
    // 왼쪽이 남은 경우
    while (i <= mid) {
        sorted[k++] = arr[i++];
    }
    // 오른쪽이 남은 경우
    while (j <= right) {
        sorted[k++] = arr[j++];
    }

    // 3단계: 임시 배열에 임시로 저장된 정렬 결과를 원본 배열로 다시 복사
    for (int l = left; l <= right; l++) {
        arr[l] = sorted[l];
    }
}

// --- 2. 분할 및 정렬 함수 (Merge Sort) ---
// 재귀를 사용하여 배열을 끝까지 반으로 쪼갠 뒤, 합치는 함수를 호출
void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2; // 오버플로우를 방지하는 중간값 계산 공식

        // 1. 왼쪽 절반을 분할 정렬
        merge_sort(arr, left, mid);
        // 2. 오른쪽 절반을 분할 정렬
        merge_sort(arr, mid + 1, right);
        // 3. 정렬된 두 부분 배열을 병합
        merge(arr, left, mid, right);
    }
}

// --- 메인 드라이버 테스트 ---
int main() {
    system("chcp 65001");

    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("정렬 전 배열: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // 병합 정렬 실행 (인덱스는 0부터 n-1까지)
    merge_sort(arr, 0, n - 1);

    printf("정렬 후 배열: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
