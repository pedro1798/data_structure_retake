#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// --- 1. 병합 함수 (Merge) ---
// arr의 두 부분 [left ~ mid], [mid+1 ~ right]를 병합하여 temp 배열에 저장합니다.
void merge(int arr[], int temp[], int left, int mid, int right) {
    int i = left;      // 왼쪽 덩어리의 시작
    int j = mid + 1;   // 오른쪽 덩어리의 시작
    int k = left;      // 저장할 temp 배열의 위치 인덱스

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }

    // 남은 요소들 일괄 복사
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
}

// --- 2. 1회전 병합 패스 (Merge Pass) ---
// 크기가 s인 덩어리들을 짝지어서 병합하는 작업을 배열 전체에 대해 1번 훑습니다.
void mergePass(int initList[], int mergedList[], int n, int s) {
    int i;
    
    // 1단계: 2*s 크기만큼 짝이 완벽하게 맞아떨어지는 구간들을 모두 병합
    for (i = 0; i <= n - 2 * s; i += 2 * s) {
        // initList를 병합해서 mergedList에 저장
        merge(initList, mergedList, i, i + s - 1, i + 2 * s - 1);
    }

    // 2단계: 끝에 남은 자투리 데이터 처리 (매우 중요!)
    if (i + s < n) {
        // 남은 데이터가 s개보다 많아서, 크기가 s인 덩어리 1개와 그보다 작은 덩어리 1개가 남은 경우
        merge(initList, mergedList, i, i + s - 1, n - 1);
    } else {
        // 남은 데이터가 s개 이하라서, 병합할 짝꿍이 없는 경우 (그냥 그대로 다음 배열로 복사)
        for (int j = i; j < n; j++) {
            mergedList[j] = initList[j];
        }
    }
}

// --- 3. 반복적 병합 정렬 (Iterative Merge Sort) 본체 ---
void merge_sort_iterative(int arr[], int n) {
    // 결과를 임시로 담을 배열 동적 할당
    int* temp = (int*)malloc(n * sizeof(int));
    if (temp == NULL) return; // 메모리 할당 실패 방어
    
    int s = 1; // 처음에는 덩어리 크기(segment size) 1부터 시작

    while (s < n) {
        // Ping: 원본(arr)에서 임시(temp)로 병합
        mergePass(arr, temp, n, s);
        s *= 2; // 덩어리 크기 2배 증가 (1 -> 2 -> 4 ...)

        // Pong: 임시(temp)에서 다시 원본(arr)으로 병합
        // 이렇게 하면 매번 temp에서 arr로 복사하는 for문을 쓸 필요가 없음!
        mergePass(temp, arr, n, s);
        s *= 2; 
    }

    free(temp); // 동적 할당 해제
}


// --- 메인 드라이버 테스트 ---
int main() {
    system("chcp 65001");

    int arr[] = {26, 5, 77, 1, 61, 11, 59, 15, 48, 19};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("정렬 전 배열: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    merge_sort_iterative(arr, n);

    printf("정렬 후 배열: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    return 0;
}
