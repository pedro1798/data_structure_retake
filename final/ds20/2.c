/*
 * 2022117156 박상준
 *
 */

/*
 * rmergeSort(), listMerge()
 */

#include <stdio.h>
#include <stdlib.h>
#define MAX_STACK_SIZE 100

typedef struct element {
    int key;
} element;

element a[MAX_STACK_SIZE] = {0};
int link[MAX_STACK_SIZE] = {0};
int total_n = 0; 

void printState() {
    printf("       ");
    for (int i = 0; i <= total_n; i++) printf("[%2d]", i);
    printf("\n link: ");
    for (int i = 0; i <= total_n; i++) printf("%4d", link[i]);
    printf("\n    a:    -");
    for (int i = 1; i <= total_n; i++) printf("%4d", a[i].key);
    printf("\n\n");
}

int listMerge(element a[], int link[], int start1, int start2) {
    /* last1, last2는 a의 인덱스 */

    /* 
     * 함수 호출마다 lastResult = 0 으로 초기화하는 이유: 더미 헤드(Dummy Head)
     * for문의 첫 바퀴에서 처음으로 작은 값을 발견하면 
     * link[lastResult] = last1; (즉, link[0] = last1;)이 실행됨.
     * link[0]에는 이번 병합 작업으로 탄생할 새 리스트의 첫 번째 원소 인덱스가 저장됨
     * 이후 lastResult는 갱신되며 꼬리(Tail)를 따라가면서 다음 원소들을 계속 이어 붙임.
     * 마지막에 return link[0];을 통해, 방금 엮어낸 새 리스트의 시작 인덱스를 
     * 자신을 호출한 rmergeSort에게 반환!
     */

    int last1, last2, lastResult = 0;

    for (last1 = start1, last2 = start2; last1 && last2;) {
        if (a[last1].key <= a[last2].key) {
            /* link[lastResult]에 작은 값의 인덱스를 할당하고 chaining */
            link[lastResult] = last1;
            /* listResult  업데이트 */
            lastResult = last1; 
            /* last1 다음으로 작은 값의 인덱스를 할당 */
            /* curr = curr->link 와 같은 역할 */
            last1 = link[last1];
        } else {
            link[lastResult] = last2;
            lastResult = last2; 
            last2 = link[last2];
        }
    }
    /* 한 분할이 다 입력되면 나머지를 flush */
    if (last1 == 0) link[lastResult] = last2;
    else link[lastResult] = last1;

    printf("\nlistMerged(a, link, %d, %d)\n", start1, start2);
    printState();

    return link[0];
}

int rmergeSort(element a[], int link[], int left, int right) {
    printf("rmergeSort<a, link, %d, %d>\n", left, right);
    
    int mid;
    /* bounded range 길이가 1이 되면 리턴 */
    if (left >= right) {
        link[left] = 0;
        return left;
    }

    /* 분할된 영역 길이가 1보다 클 때 재귀 정렬 */
    mid = (left + right) / 2;
    
    int right_head = rmergeSort(a, link, mid + 1, right);
    int left_head  = rmergeSort(a, link, left, mid);

    return listMerge(a, link, left_head, right_head);
}

void printSorted(int head, int link[]) {
    printf("<<<<<<<<<<<<<<<<<< Sorted List >>>>>>>>>>>>>>>>>>\n");
    int curr = head;
    while (curr != 0) {
        printf("%d ", a[curr].key);
        curr = link[curr];
    }
    printf("\n");
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt\n");
        exit(EXIT_FAILURE);
    }

    fscanf(fp, "%d", &total_n);

    for (int i = 1; i <= total_n; i++) 
        fscanf(fp, "%d", &a[i].key);

    printf("<<<<<<<<<< starting from initial %d chains, >>>>>>>>>>>>\n", total_n);
    printf("<<<<<<<<<< each of which has one node >>>>>>>>>>>>\n");
    
    printState();

    printf("<<<<<<<<<< executing recursive merge sort >>>>>>>>>>\n");
    
    int head = rmergeSort(a, link, 1, total_n);

    printSorted(head, link);

    fclose(fp);

    return 0;
}
