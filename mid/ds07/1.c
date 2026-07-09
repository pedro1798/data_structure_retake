/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define MAX_STACK_SIZE 5
#define MAX_NAME_SIZE 100

typedef struct {
    int id; // unique id
    char name[MAX_NAME_SIZE]; // last name
} element;

element stack[MAX_STACK_SIZE];

int top = -1;

void push (element item);
element pop();
element stackEmpty();
void stackFull();

int main() {
    char input[80];
    char *delimeter = " \n";
    char *op = NULL;
    element student;
    int cnt;

    printf("<< stack operations where MAX_STACK SIZE is %d>>\n"
           , MAX_STACK_SIZE);
    printf("push 1 Jung\npop\n\n");
    printf("**************************\n");

    while (1) {
        gets(input);
        op = strtok(input, delimeter);

        if (!strcmp(op, "push")) {
            sscanf(input + strlen(op)+1, "%d%s", &student.id, student.name);
            push(student);
            // printf("top is %d\n", top);
        } else if (!strcmp(op, "pop")) {
            element item = pop();
            if (!item.id) {
                fprintf(stderr, "stack is empty, cannot delete element.");
                exit(EXIT_FAILURE);
            }
        } else if (!strcmp(op, "quit")) 
            break;
        else 
            printf("wrong command! try again!\n");
    }

    return 0;
}

void push(element item) 
{ /* add an item to the global stack */
    if (top >= MAX_STACK_SIZE-1)
        stackFull(); /* final state */
    stack[++top] = item;
}

element pop() 
{ /* delete and return the top element from the stack */
    if (top == -1) 
        return stackEmpty(); /* returns an error key */
    return stack[top--];
}

element stackEmpty() {
    return (element){.id = 0};
}

void stackFull() {
    // final state
    fprintf(stderr, "stack is full, cannot add element\n");
    fprintf(stderr, "current stack elements : \n");
    
    while (top > -1) {
        element res = pop();
        printf("%d %s\n", res.id, res.name);
    }
    
    exit(EXIT_FAILURE);
}
