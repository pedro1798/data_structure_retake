/* available space list */
#include <stdio.h>
#include <stdlib.h>

/* 노드 구조체 정의 */
typedef struct polyNode *polyPointer;
typedef struct polyNode {
    int coef;
    int expon;
    polyPointer link;
} polyNode;

/* 전역 변수: 가용 공간 리스트의 맨 앞(Top)을 가리키는 포인터 */
polyPointer avail = NULL;

/* 1. 노드 할당 함수 (malloc 대체) */
polyPointer getNode(void) {
    polyPointer node;

    if (avail != NULL) {
        /* Case A: 재활용할 노드가 있다면 avail 리스트에서 하나 꺼내옴 */
        node = avail;
        avail = avail->link;
    } else {
        /* Case B: 재활용할 노드가 없다면 시스템에 새로 할당(malloc) 요청 */
        node = (polyPointer)malloc(sizeof(polyNode));
        if (node == NULL) {
            fprintf(stderr, "메모리 할당 에러\n");
            exit(EXIT_FAILURE);
        }
    }
    return node;
}

/* 2. 단일 노드 반환 함수 (free 대체) */
void retNode(polyPointer node) {
    /* 반환할 노드를 avail 리스트의 맨 앞에 끼워 넣음 (Stack의 Push와 완벽히 동일) */
    node->link = avail;
    avail = node;
}

/* 3. 원형 연결 리스트 전체를 한 번에 반환하는 함수 (엄청난 속도 향상!) */
void erase(polyPointer *ptr) {
    polyPointer temp;

    if (*ptr != NULL) {
        temp = (*ptr)->link;    /* temp는 리스트의 첫 번째 노드를 가리킴 */
        (*ptr)->link = avail;   /* 리스트의 맨 끝(ptr)을 기존 avail 리스트에 연결 */
        avail = temp;           /* avail의 시작점을 방금 반환한 리스트의 첫 노드로 변경 */
        *ptr = NULL;            /* 원래 리스트 포인터는 안전하게 비움 */
    }
}
