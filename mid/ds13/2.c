/* 연결 스택(Linked Stack) 스니펫 */

#include <stdio.h>
#include <stdlib.h>

/* 1. 스택 노드 구조체 정의 */
typedef struct stackNode *stackPointer;
typedef struct stackNode {
    int data;
    stackPointer link;
} stackNode;

/* 함수 원형 선언 */
void push(stackPointer *top, int data);
int pop(stackPointer *top);
void printStack(stackPointer top);
void freeStack(stackPointer *top);

int main() {
    /* 초기 스택은 비어있는 상태(NULL)로 시작합니다. */
    stackPointer top = NULL;

    printf("--- 데이터 Push ---\n");
    push(&top, 10);
    push(&top, 20);
    push(&top, 30);
    printStack(top); /* 기대 결과: Top -> 30 -> 20 -> 10 -> NULL */

    printf("\n--- 데이터 Pop ---\n");
    printf("Pop 된 데이터: %d\n", pop(&top));
    printf("Pop 된 데이터: %d\n", pop(&top));
    printStack(top); /* 기대 결과: Top -> 10 -> NULL */

    /* 프로그램 종료 전 남은 메모리 모두 해제 */
    freeStack(&top);

    return 0;
}

/* 2. 스택에 데이터 추가 (연결 리스트의 '맨 앞' 삽입과 완벽히 동일) */
void push(stackPointer *top, int item) {
    stackPointer temp = (stackPointer)malloc(sizeof(stackNode));
    if (temp == NULL) {
        fprintf(stderr, "메모리 할당 에러\n");
        exit(EXIT_FAILURE);
    }
    temp->data = item;
    
    /* 새로 만든 노드가 기존의 top을 가리키게 하고, top을 새 노드로 변경 */
    temp->link = *top;
    *top = temp;
}

/* 3. 스택에서 데이터 빼기 (연결 리스트의 '맨 앞' 삭제와 완벽히 동일) */
int pop(stackPointer *top) {
    stackPointer temp = *top;
    int popData;

    /* 스택이 비어있는지 확인 */
    if (temp == NULL) {
        fprintf(stderr, "Stack is empty, cannot pop element.\n");
        exit(EXIT_FAILURE);
    }

    popData = temp->data;    /* 반환할 데이터 백업 */
    *top = temp->link;       /* top 포인터를 그 다음 노드로 한 칸 내림 */
    free(temp);              /* 맨 위에 있던 껍데기 노드 메모리 해제 */

    return popData;
}

/* 4. 스택 내용 출력 (Top부터 바닥까지 순회) */
void printStack(stackPointer top) {
    printf("Current Stack [Top]: ");
    for (; top != NULL; top = top->link) {
        printf("%d -> ", top->data);
    }
    printf("NULL (Bottom)\n");
}

/* 5. 스택 전체 메모리 반환 함수 (Memory Free) */
void freeStack(stackPointer *top) {
    stackPointer curr = *top;
    stackPointer next;

    while (curr != NULL) {
        next = curr->link;
        free(curr);
        curr = next;
    }
    *top = NULL;
    printf("\n--- 스택 메모리 해제 완료 ---\n");
}
