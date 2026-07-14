#include <stdio.h>

// --- 삽입 정렬 함수 ---
void insertion_sort(int arr[], int n) {
    int i, j, key;

    // 인덱스 1부터 시작합니다. (인덱스 0은 이미 정렬된 상태라고 가정)
    for (i = 1; i < n; i++) {
        key = arr[i]; // 현재 삽입할 타겟 데이터 (슬라이드의 R_i)

        // 내 앞(i-1)부터 역순으로 탐색하며, key가 들어갈 알맞은 자리를 찾습니다.
        // 조건: 인덱스가 0 이상이고, 앞에 있는 데이터가 내(key)보다 클 때만 루프 실행
        for (j = i - 1; j >= 0 && arr[j] > key; j--) {
            arr[j + 1] = arr[j]; // 나보다 큰 데이터는 오른쪽으로 한 칸씩 밀어냅니다.
        }

        // 루프가 끝난 자리(j)의 바로 다음 칸이 key가 들어갈 빈자리입니다.
        // 만약 조건(arr[j] > key)에 한 번도 안 걸렸다면(즉, LOO가 아니라면), 원래 자기 자리에 그대로 들어갑니다.
        arr[j + 1] = key;
    }
}


// --- 메인 드라이버 테스트 ---
int main() {
    int arr[] = {9, 5, 1, 4, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("정렬 전 배열: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    insertion_sort(arr, n);

    printf("정렬 후 배열: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
