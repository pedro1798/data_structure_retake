/*
 * 2022117156 박상준 
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다. 
 */

/*
 * push, pop 함수가 array를 heap으로 제약한다
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_ELEMENTS 200
#define HEAP_FULL(n) (n==(MAX_ELEMENTS-1))
#define HEAP_EMPTY(n) (!n)

typedef struct {
    int key;
    /* other fields */
} element;
element heap[MAX_ELEMENTS];
int n = 0;

void push(element item, int *n);
element pop(int *n);
void printHeap();

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open file\n"); 
        exit(EXIT_FAILURE);
    }

    printf("**********insert into a max heap**********\n");
    int data;
    while (fscanf(fp, "%d", &data) != EOF) {
        element temp = (element){.key = data};
        push(temp, &n);
        printHeap();
    }
    printf("**********deletion from a max heap**********\n");
    while(n) {
        pop(&n);
        printHeap();
    }

    fclose(fp);
    return 0;
}

void push(element item, int *n) {
    /* heap은 1부터 시작, CBT를 array로 관리
     * parent index * 2 = leftchild index 
     */
    int i;
    if (HEAP_FULL(*n)) {
        fprintf(stderr, "The heap is full. \n");
        exit(EXIT_FAILURE);
    }
    /* 우선 배열의 마지막에 추가 */
    i = ++(*n);
    /* root가 아니고 부모보다 클때 */
    while((i != 1) && (item.key > heap[i/2].key)) {
        /* item 자리에 부모 값을 넣는다 */
        heap[i] = heap[i/2];
        /* 인덱스를 그 부모로 이동한다 */
        i /= 2;
    }
    /* 인덱스에 아이템 값을 넣음 */
    heap[i] = item;
}

element pop(int *size) {
    /* 원소 개수 size */ 
    int parent, child;
    element item, temp;
    if (HEAP_EMPTY(*size)) {
        fprintf(stderr, "The heap is empty. \n");
        exit(EXIT_FAILURE);
    }
    item = heap[1]; /* return할 가장 큰 원소 미리 저장 */
    /* temp는 가장 마지막 값 [1:size] */
    temp = heap[(*size)--]; /* 마지막값 할당 후 후위연산(pop해서 1 줄임) */

    parent = 1; /* root부터 시작 */
    child = 2; 

    while (child <= *size) { /* 범위 안에서 */
        if ((child+1 <= *size) && /* rightChild가 존재할 때*/
            (heap[child].key < heap[child+1].key)) 
            /* 더 큰 child의 index로 업데이트 */
            child++;
        if (temp.key >= heap[child].key) break; /* temp가 자식보다 크면  리턴 */
        /* parent자리엔 최종적으로 temp 박을거임. 
         * temp 보다 큰 child가 있으면 걔를 대신 박고 아래로 내려감 
         */

        heap[parent] = heap[child]; /* 자식중에 더 큰 값을 자기 자리에 박음 */
        parent = child; /* heapify down, 자기 자리로 올린 차일드 위치로 포커스 */
        child *= 2; /* child 인덱스 재조정 */
    }
    heap[parent] = temp; /* temp가 두 자식보다 크다면 그 자리에 temp 할당 */
    return item;
}

void printHeap() {
    for (int i = 1; i <= n; i++) 
        printf("%d ", heap[i].key);
    printf("\n");
}
