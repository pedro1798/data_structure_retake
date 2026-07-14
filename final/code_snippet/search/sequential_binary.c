#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// =========================================================
// 1. 순차 탐색 (Sequential Search / Linear Search)
// 특징: 데이터 정렬 여부와 상관없이 무조건 처음부터 끝까지 찾음
// 시간 복잡도: 최악의 경우 O(N)
// =========================================================
int sequential_search(int arr[], int n, int target, int *comparisons) {
    *comparisons = 0;
    
    for (int i = 0; i < n; i++) {
        (*comparisons)++;
        if (arr[i] == target) {
            return i; // 찾으면 해당 인덱스 반환
        }
    }
    return -1; // 끝까지 다 봤는데 없으면 -1 반환
}


// =========================================================
// 2. 이진 탐색 (Binary Search)
// 특징: 데이터가 **반드시 오름차순(또는 내림차순)으로 정렬**되어 있어야만 사용 가능
// 시간 복잡도: 최악의 경우 O(log N) (탐색 범위가 절반씩 줄어듦)
// =========================================================
int binary_search(int arr[], int n, int target, int *comparisons) {
    int low = 0;
    int high = n - 1;
    *comparisons = 0;

    while (low <= high) {
        (*comparisons)++;
        // (low + high) / 2 와 같지만, 값이 너무 클 때 발생하는 오버플로우 방지용 공식
        int mid = low + (high - low) / 2; 

        if (arr[mid] == target) {
            return mid; // 정답을 찾음!
        } 
        else if (arr[mid] > target) {
            // 중간값보다 타겟이 작으면, 왼쪽 절반만 탐색 (high를 mid 왼쪽으로 당김)
            high = mid - 1;
        } 
        else {
            // 중간값보다 타겟이 크면, 오른쪽 절반만 탐색 (low를 mid 오른쪽으로 밈)
            low = mid + 1;
        }
    }
    return -1; // low와 high가 교차할 때까지 못 찾으면 없는 것임
}


// --- 메인 드라이버 테스트 ---
int main() {
    system("chcp 65001"); // 윈도우 한글 깨짐 방지

    // 이진 탐색을 위해 배열은 반드시 "정렬된 상태"로 준비합니다.
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 72; // 찾고자 하는 값
    int index, comps;

    printf("탐색할 배열: [2, 5, 8, 12, 16, 23, 38, 56, 72, 91]\n");
    printf("찾는 값: %d\n\n", target);

    // 1. 순차 탐색 테스트
    index = sequential_search(arr, n, target, &comps);
    if (index != -1) {
        printf("[순차 탐색] 인덱스 %d에서 찾음! (비교 횟수: %d번)\n", index, comps);
    } else {
        printf("[순차 탐색] 값을 찾을 수 없습니다.\n");
    }

    // 2. 이진 탐색 테스트
    index = binary_search(arr, n, target, &comps);
    if (index != -1) {
        printf("[이진 탐색] 인덱스 %d에서 찾음! (비교 횟수: %d번)\n", index, comps);
    } else {
        printf("[이진 탐색] 값을 찾을 수 없습니다.\n");
    }

    return 0;
}
