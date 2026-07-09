/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define MAX_QUEUE_SIZE 5
#define MAX_NAME_SIZE 100

typedef struct {
    int id; // unique id
    char name[MAX_NAME_SIZE]; // last name
} element;

element queue[MAX_QUEUE_SIZE];

int rear = -1;
int front = -1;

void addq(element item);
element deleteq();
void queueFull();
element queueEmpty();

int main() {
    char input[80];
    char *delimeter = " \n"; /* 공백문자와 이스케이프 문자 */
    char *op = NULL;
    element student;
    int cnt;

    printf("<< linear queue operations where MAX_QUEUE_SIZE is %d>>\n"
        , MAX_QUEUE_SIZE);
    printf("add 1 Jung\ndelete\n");
    printf("\n*******************************\n");

    while (1) {
        gets(input);
        /* char *strtok(char *str, const char *delim); */
        op = strtok(input, delimeter);

        /* int input[80] */
        if (!strcmp(op, "add")) {
            sscanf(input + strlen(op)+1, 
                   "%d%s", &student.id, student.name);
            addq(student);
        } else if (!strcmp(op, "delete")) {
            /* queueEmpty일 때 return item의 id 0 */
            element item = deleteq();
            if (!item.id) { 
                fprintf(stderr, "queue is empty, cannot delete element.\n");
                exit(EXIT_FAILURE);
            }
        } else if (!strcmp(op, "quit")) 
            break;
        else 
            printf("wrong command! try again!\n");
    }

    return 0;
}

/* 수정 X */
void addq(element item) 
{ /* add and item to the queue */
    if (rear == MAX_QUEUE_SIZE - 1)
        queueFull(); 
    queue[++rear] = item;
}

/* 수정 X */
element deleteq() 
{ /* remove element at the front of the queue */
    if (front == rear)
        return queueEmpty(); /* return the error key */ 
    /* 값을 명시적으로 지우진 않는다. 선형 큐에선 front, rear 범위로 validity 판단 */
    return queue[++front];
}

void queueFull() { /* addq에서 rear = (MAX_QUEUE_SIZE - 1) 일 때 호출 */
    if (front == -1) {
        fprintf(stderr, "Queue is full, cannot add element\n");
        fprintf(stderr, "current queue elements :\n");
    
        while (front != rear) {
            element item = deleteq();
            if (item.id) { /* item.id != 0이면 */
                printf("%d %s\n", item.id, item.name);
            }
        }
        exit(EXIT_FAILURE); 
    } else { /* 선형 큐 앞자리에 빈공간이 존재할 때 shift */
        int i, j = 0;
        for (i = front + 1; i <= rear; i++) {
            queue[j++] = queue[i];
        }
        rear = rear - (front + 1); 
        front = -1;               
        printf("array shifting...\n");
    }
}
/*
element queueEmpty() {
    element res;
    res.id = 0;
    return res;
}
*/

element queueEmpty() {
    element res = { 0, "" };
    return res;
}