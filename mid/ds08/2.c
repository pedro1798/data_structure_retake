/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define MAX_NAME_SIZE 100

#define MALLOC(p,s)\
    if (!((p) = malloc(s))) {\
    	fprintf(stderr, "Insufficient memory.");\
        exit(EXIT_FAILURE);\
    }

typedef struct {
    int id; // unique id
    char name[MAX_NAME_SIZE]; // last name
} element;

element *queue;
int capacity = 2;
int rear = 0;
int front = 0;

void addq(element item);
element deleteq();
void queueFull();
element queueEmpty();
void copy(element *a, element *b, element *c); 

int main() {
    char input[80];
    char *delimeter = " \n";
    char *op = NULL;
    element student;
    int cnt;
    
    MALLOC(queue, capacity * sizeof(*queue));

    printf("<< circular queue operations where the initial capacity is %d>>\n", capacity);
    printf("add 1 Jung\ndelete\n");
    printf("\n*******************************\n");

    while (1) {
        gets(input);
        op = strtok(input, delimeter);

        if (!strcmp(op, "add")) {
            sscanf(input + strlen(op)+1, 
                   "%d%s", &student.id, student.name);
            addq(student);
        } else if (!strcmp(op, "delete")) {
            element item = deleteq();
            if (!item.id) { 
                fprintf(stderr, "queue is empty, cannot delete element.\n");
                exit(EXIT_FAILURE);
            } else 
                printf("deleted item : %d %s\n", item.id, item.name);
        } else if (!strcmp(op, "quit"))
            break;
        else 
            printf("wrong command! try again!\n");
    }

    return 0;
}

/* 수정 X */
void addq(element item) 
{ /* add an item to the queue */
    rear = (rear+1) % capacity;
    /* 일단 rear 을 한칸 밀고 조건 검사 */
    if (front == rear) /* front == rear이면 queuefull() 호출 */
        queueFull(); /* double capacity*/
    queue[rear] = item;
}

/* 수정 X */
element deleteq() 
{ /* remove front element from the queue */
    element item;
    if (front == rear) 
        return queueEmpty(); /* return an error key */
    front = (front + 1) % capacity;
    /* 삭제된 element 다음 element를 리턴 */
    return queue[front];
}

void queueFull() 
{ /* queue Full: 전체 배열에서 1칸(front)만 비어있고 나머지 칸에 데이터가 연속으로 꽉 채워져 있다는 의미 */ 
    int start;
    element *newQueue; 
    /* (2 * capacity): 수용량, sizeof(*queue): sizeof(element) */
    MALLOC(newQueue, 2 * capacity * sizeof(*queue));

    /* 첫 번째 윈소가 0에 있을 때 front 는 capacity-1에 위치, 1더하면 인덱스 넘어감 */
    start = (front + 1) % capacity; /* 실제 데이터의 위치 */
    
    /* 조건 검사를 위해 미리 증가시켰던 rear를 원래 위치로 되돌리는 용도 */
    rear = (rear - 1 + capacity) % capacity;
    
    /* queueFull이니까 큐 내부에 빈 인덱스는 단 하나 (front)*/
    if (start < 2) /* start가 0이거나 1일 때(start < 2)는 데이터가 끊기지 않고 한 덩어리로 모여있다. */
    /* 그 경우 한 번만 copy하면 됨 */
        copy(queue+start, queue+start+capacity-1, newQueue);
    else {
        copy(queue+start, queue+capacity, newQueue); /* start부터 기존 큐 끝까지 newQueue에 복사 */
        /* 기존 queue 시작점부터 rear chunk 끝까지 */
        copy(queue, queue+rear+1, newQueue+capacity-start); 
    }
    front = 2 * capacity - 1; /* doubling 후 0에 첫 번째 원소 위치 */
    rear = capacity - 2; /* capacity - 1칸이 가득 찬 상태니까 */
    capacity *= 2;
    free(queue); /* 기존 queue에 할당된 공간 해제 */
    queue = newQueue; 

    printf("queue capacity is doubled,\n");
    printf("current queue capacity is %d.\n", capacity);
}

/*
element queueEmpty() {
    element res;
    res.id = 0;
    return res;
}*/
element queueEmpty() {
    return (element){.id = 0};
}

void copy(element *a, element *b, element *c) {
    while (a != b)
        *c++ = *a++;
}
