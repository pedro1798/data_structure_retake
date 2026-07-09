#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPR_SIZE 80
#define MAX_STACK_SIZE 100

char expr[MAX_EXPR_SIZE]; /* postfix expression */
int stack[MAX_STACK_SIZE];
int top = -1; /* 스택 초기값은 -1이 정석입니다 */

typedef enum {
    lparen, rparen, plus, minus, times, divide, mod, eos, operand
} precedence;

/* 함수 원형 선언 */
void push(int);
int pop();
void stackEmpty();
void stackFull();
int eval();
/* 주소값을 받기 위해 포인터 변수로 수정 */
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

void push(int item) { 
    /* add an item to the global stack */
    if (top >= MAX_STACK_SIZE - 1)
        stackFull(); 
    stack[++top] = item;
}

int pop() { 
    /* delete and return the top element from the stack */
    if (top == -1) 
        stackEmpty(); 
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

/* 전역 배열 epxr에서 getToken으로 eos까지 한 단어씩 읽어서 스택을 통해 계산 */
/* operand 토큰은 stack에 push, operator면 operand 꺼내서 계산 후 push */
int eval() {
    precedence token;
    char symbol;
    int op1, op2;
    int n = 0; /* counter for the expr string */
    top = -1;  /* 스택 초기화 */
    
    /* getToken에 주소값을 넘김 */
    token = getToken(&symbol, &n); 
    
    while (token != eos) {
        if (token == operand)
            push(symbol - '0'); /* 문자를 숫자로 변환하여 스택에 삽입 */
        else {
            /* 연산자를 만나면 스택에서 두 개의 피연산자를 꺼냄 */
            op2 = pop(); // 먼저 꺼낸 것이 뒤쪽 피연산자
            op1 = pop(); // 나중에 꺼낸 것이 앞쪽 피연산자
            
            switch(token) {
                case plus: push(op1 + op2); break;
                case minus: push(op1 - op2); break;
                case times: push(op1 * op2); break;
                case divide: push(op1 / op2); break;
                case mod: push(op1 % op2); break;
            }
        }
        token = getToken(&symbol, &n); /* 다음 문자 읽기 */
    }
    return pop(); /* 최종 계산 결과 반환 */
}

/* 매개변수를 포인터로 받아 원본 symbol과 n의 값을 직접 변경 */
precedence getToken(char *symbol, int *n) {
    /* (*n)을 1 증가시키면서 expr 배열의 문자를 *symbol에 저장 */
    *symbol = expr[(*n)++]; 
    
    switch(*symbol) {
        case '(': return lparen;
        case ')': return rparen;
        case '+': return plus;
        case '-': return minus;
        case '/': return divide;
        case '*': return times; /* 기호 누락 수정 */
        case '%': return mod;
        case '\0': return eos;
        default: return operand; /* 숫자인 경우 */
    }
}
