/*
 * 2022117156 박상준 
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다. 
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
    int i;
    if (HEAP_FULL(*n)) {
        fprintf(stderr, "The heap is full. \n");
        exit(EXIT_FAILURE);
    }
    /* 우선 배열의 끝에 추가 */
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
    item = heap[1]; /* return할 가장 큰 원소 */
    /* temp는 가장 작은 값 */
    temp = heap[(*size)--]; /* index 1부터 시작하므로 후위연산(pop해서 size 1 줄임) */
    parent = 1; /* root부터 시작 */
    child = 2; 
    while (child <= *size) { /* 범위 안에서 */
        if ((child+1 <= *size) && /* rightChild가 존재할 때 더 큰 값으로 업데이트 */
            (heap[child].key < heap[child+1].key))
            child++;
        if (temp.key >= heap[child].key) break; /* temp가 자식보다 크면 리턴 */
        heap[parent] = heap[child]; /* temp가 들어갈 parent 자리에 temp보다 큰 값을 넣음 */
        parent = child; /* heapify down */
        child *= 2; /* child로 업데이트한 parent의 leftChild */ 
    }
    heap[parent] = temp; /* temp가 두 자식보다 크다면 그 자리에 temp 할당 */
    return item;
}

void printHeap() {
    for (int i = 1; i <= n; i++) 
        printf("%d ", heap[i].key);
    printf("\n");
}
