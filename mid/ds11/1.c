 /* 
  * 2022117156 박상준
  * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
  */

#include <stdio.h>
#include <stdlib.h>
#define MALLOC(p, s) { \
    (p) = malloc((s)); \
    if ((p) == NULL) { \
        fprintf(stderr, "메모리 할당 실패\n"); \
        exit(EXIT_FAILURE); \
    } \
}

typedef struct listNode *listPointer;
typedef struct listNode {
    int data;
    listPointer link;
} listNode;
listPointer first = NULL;

void find(listPointer first, listPointer *x, int data);
void insert(listPointer *first, listPointer x, int data);
void delete(listPointer *first, listPointer trail, listPointer x);
void printList(listPointer first);

int main() {
    int data;
    listPointer x; /* 탐색 노드 */
    listPointer trail; /* x 의 직전 노드 */

    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open the file\n");
        exit(EXIT_FAILURE);
    }

    while (fscanf(fp, "%d", &data) != EOF) {
        find(first, &x, data); /* find insert position */

        /* insert a new node with the data into the chain first
         * after node x */
        insert(&first, x, data); 
    }

    printList(first);

    while (first != NULL && first->data <= 50) delete(&first, NULL, first);
    printf("After deleting nodes with data less than and equal to 50\n");
    printList(first);

    listPointer curr = first;
    listPointer next;

    while (curr != NULL) {
        next = curr->link; 
        free(curr);
        curr = next;
    }
    first = NULL;

    fclose(fp);
    return 0;
}

void find(listPointer first, listPointer *x, int data) {
    listPointer pre = NULL; // 탐색 직전 노드 
    listPointer trav = first; // 탐색중인 노드

    while (trav != NULL && trav->data < data) {
        pre = trav;
        trav = trav->link;
    }
    *x = pre;
}
void insert(listPointer *first, listPointer x, int data) {
    listPointer temp;
    MALLOC(temp, sizeof(*temp));
    temp->data = data;

    if (x == NULL) { /* 노드가 비었거나 data가 가장 작을 때 */
        temp->link = *first; /* first가 가리키는 값을 temp가 가리킴 */
        *first = temp; /* temp가 첫 번째가 됨 */
    } else {
        temp->link = x->link;
        x->link = temp;
    }
}

void delete(listPointer *first, listPointer trail, listPointer x) {
    if (trail) /* 제거할 노드 앞에 다른 노드가 있는 경우 */
        trail->link = x->link;
    else 
        *first = (*first)->link;
    free(x);
}

void printList(listPointer first) {
    printf("The ordered list contains:\n");
    int i = 0;
    for (;first; first = first->link) {
        printf("%4d", first->data);
        if (++i % 10 == 0) printf("\n");
    }
    printf("\n");
}
