/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPR_SIZE 80
#define MAX_STACK_SIZE 100

char expr[MAX_EXPR_SIZE]; /* postfix expression */
int stack[MAX_STACK_SIZE];
int top = 1;

typedef enum {lparen, rparen, plus, minus, times,
              divide, mod, eos, operand} precedence;

void push (int);
int pop();
void stackEmpty();
void stackFull();
int eval();
precedence getToken(char *symbol, int *n);

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open the file\n");
        exit(EXIT_FAILURE);
    }
    fscanf(fp, "%s", expr);

    printf("postfix expression : %s\n", expr);
    printf("the evaluation value : %d\n", eval());

    fclose(fp);

    return 0;
}

void push(int item)
{ /* add an item to the global stack */
    if (top >= MAX_STACK_SIZE-1)
        stackFull(); /* final state */
    stack[++top] = item;
}

int pop()
{ /* delete and return the top element from the stack */
    if (top == -1) stackEmpty(); /* returns an error key */
    return stack[top--];
}

void stackEmpty() {
    fprintf(stderr, "stack is empty, cannot delete element\n");
    exit(EXIT_FAILURE);
}

void stackFull() {
    fprintf(stderr, "stack is full, cannot add element\n");
    exit(EXIT_FAILURE);
}

int eval() {
    precedence token;
    char symbol;
    int op1, op2;
    int n = 0; /* counter for the expr string */
    top = -1;
    token = getToken(&symbol, &n);
    while (token != eos) {
        if (token == operand)
            push(symbol-'0'); /* stack insert */
        else {
            op2 = pop();
            op1 = pop();

            switch(token) {
                case plus: push(op1+op2); break;
                case minus: push(op1-op2); break;
                case times: push(op1*op2); break;
                case divide: push(op1/op2); break;
                case mod: push(op1%op2); 
            }
        }
        token = getToken(&symbol, &n);
    }
    return pop();
}

precedence getToken(char *symbol, int *n) {
    *symbol = expr[(*n)++];
    switch(*symbol) {
        case '(': return lparen;
        case ')': return rparen;
        case '+': return plus;
        case '-': return minus;;
        case '/': return divide;
        case '*': return times;
        case '%': return mod;
        case '\0': return eos;
        default: return operand;
    }
}
