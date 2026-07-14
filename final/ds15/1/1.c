/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPR_SIZE 80
#define MAX_STACK_SIZE 100

char expr[MAX_EXPR_SIZE]; /* postfix expression */
FILE *fp2;
int top = -1;

typedef enum {
    lparen, rparen, plus, minus, times, divide, mod,
    bit_not, bit_and, bit_or,  /* 추가된 연산자: ~, &, | */
    eos, operand
} precedence;

int isp[] = {0, 19, 12, 12, 13, 13, 13, 14, 10,  8,  0};

int icp[] = {20, 19, 12, 12, 13, 13, 13, 15, 10,  8,  0};

precedence stack[MAX_STACK_SIZE];

void push (precedence);
precedence pop();
void stackEmpty();
void stackFull();
void postfix();
precedence getToken(char *symbol, int *n);
void printToken(precedence);

int main() {
    /* infix 입력 */
    FILE *fp1 = fopen("infix.txt", "r");
    /* 출력 받는 파일 */
    fp2 = fopen("postfix.txt", "w");
    if (!fp1) { fprintf(stderr, "cannot open infix.txt\n"); exit(EXIT_FAILURE); }
    if (!fp2) { fprintf(stderr, "cannot open postfix.txt\n"); exit(EXIT_FAILURE); }

    fscanf(fp1, "%s", expr);

    printf("<<<<<<<<<< infix to postfix >>>>>>>>>>\n");
    fputs("<<<<<<<<<< infix to postfix >>>>>>>>>>\n", fp2);

    printf("infix expression: %s\n", expr);
    fprintf(fp2, "infix expression: %s\n", expr);

    postfix();

    fclose(fp1);
    fclose(fp2);

    return 0;
}

void push(precedence item)
{ /* add an item to the global stack */
    if (top >= MAX_STACK_SIZE-1)
        stackFull(); /* final state */
    stack[++top] = item;
}

precedence pop()
{ /* delete and return the top element from the stack */
    if (top == -1) stackEmpty(); /* returns an error key */
    return stack[top--]; /* 후위연산 */
}

void stackEmpty() {
    fprintf(stderr, "stack is empty, cannot delete element\n");
    exit(EXIT_FAILURE);
}

void stackFull() {
    fprintf(stderr, "stack is full, cannot add element\n");
    exit(EXIT_FAILURE);
}

void postfix() {
    /* infix 를 postfix로 출력 */
    printf("postfix expression: ");
    fputs("postfix expression: ", fp2);

    char symbol;
    /* 토큰 자료형은 우선순위 */ 
    precedence token;
    int n = 0;
    top = 0;
    stack[0] = eos;

    /* getToken 은 global list expr에서 한 글자씩 읽음 */
    for (token = getToken(&symbol, &n); /* 초기화 */
        token != eos; /* 조건식 */
        token = getToken(&symbol, &n)) {
        if (token == operand) {
            /* 중위표기식에서 operand를 읽으면 그냥 출력 */
            printf("%c", symbol);
            fputc(symbol, fp2);
        }
        else if (token == rparen) {
            /* ')' 를 읽으면 '(' 만날 때 까지 출력 */
            while (stack[top] != lparen)
                printToken(pop());
            pop(); /* '(' 는 출력하지 않고 pop */
        } else {
            /* in stack precedence가 incoming token precedence보다
             * 우선순위가 크거나 같다면 스택의 operator을 pop, print 후
             * incoming tocken을 stack 에 push
             */
            while (isp[stack[top]] >= icp[token])
                printToken(pop());
            push(token);
        }
    }
    /* 토큰을 다 읽었는데 스택에 남은 character가 있다면 flush */
    while ((token = pop()) != eos)
           printToken(token);
    printf("\n");
    fputc('\n', fp2);
}

precedence getToken(char *symbol, int *n) {
    *symbol = expr[(*n)++];
    switch(*symbol) {
        case '(': return lparen;
        case ')': return rparen;
        case '+': return plus;
        case '-': return minus;
        case '/': return divide;
        case '*': return times;
        case '%': return mod;
        case '~': return bit_not;
        case '&': return bit_and;
        case '|': return bit_or;
        case '\0': return eos;
        default: return operand;
    }
}

void printToken(precedence token) {
    char c;
    switch (token) {
        case lparen:  c = '('; break; /* we don't use */
        case rparen:  c = ')'; break; /* we don't use */
        case plus:    c = '+'; break;
        case minus:   c = '-'; break;
        case times:   c = '*'; break;
        case divide:  c = '/'; break;
        case mod:     c = '%'; break;
        case bit_not: c = '~'; break;
        case bit_and: c = '&'; break;
        case bit_or:  c = '|'; break;
        default: return;
    }
    putchar(c);
    fputc(c, fp2);
}
