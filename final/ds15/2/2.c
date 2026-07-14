/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

/*
 * stack 사용, 논리식 연산, makeBinTree(), postorderEval() 주목 
 */

#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define MAX_EXPR_SIZE 80
#define MAX_STACK_SIZE 100

char expr[MAX_EXPR_SIZE] = {0}; /* postfix expression */
int top = -1;

typedef enum {
    lparen, rparen, plus, minus, times, divide, mod,
    bit_not, bit_and, bit_or,  /* 추가된 연산자: ~, &, | */
    eos, operand
} precedence;

typedef struct node *treePointer;
typedef struct node {
    treePointer leftChild, rightChild;
    char character;
    precedence prec;
    short int value; /* TRUE, FALSE */
} tNode;

treePointer root = NULL;

int isp[] = {0, 19, 12, 12, 13, 13, 13, 14, 10,  8,  0};
int icp[] = {20, 19, 12, 12, 13, 13, 13, 15, 10,  8,  0};

treePointer stack[MAX_STACK_SIZE];

void push (treePointer);
treePointer pop();
void stackEmpty();
void stackFull();
precedence getToken(char *symbol, int *n);
treePointer makeNode(char character, precedence prec);
void printToken(precedence);
treePointer makeBinTree();
void inorder(treePointer ptr);
int postorderEval(treePointer node, int a, int b, int c); 

int main() {
    printf("********* satisfiability problem ***********\n");
    printf("Note: For efficiency, &, |, ~ are used instead of\nlogical and(&&), logical or(||), logical not(!)\n");
    printf("********************************************\n");
    FILE *fp = fopen("postfix.txt", "r");
    if (!fp) { fprintf(stderr, "cannot open postfix.txt\n"); exit(EXIT_FAILURE); }

    fscanf(fp, "%s", expr);
    printf("input string(postfix)    : %s\n\n", expr);
    fclose(fp); 

    printf("creating binary tree for satisfiability algorithm...\n\n");

    root = makeBinTree();

    printf("inorder traversal        : ");
    inorder(root);
    printf("\n\n");

    printf("for all combinations of (a, b, c)...\n");
    for (int a = 1; a >= 0; a--) {
        for (int b = 1; b >= 0; b--) {
            for (int c = 1; c >= 0; c--) {
                int result = postorderEval(root, a, b, c);

                printf("(%c, %c, %c) is %s\n",
                       a ? 't' : 'f',
                       b ? 't' : 'f',
                       c ? 't' : 'f',
                       result ? "TRUE" : "FALSE");
            }
        }
    }
    return 0;
}

treePointer makeNode(char character, precedence prec) {
    treePointer temp = malloc(sizeof(*temp));
    temp->leftChild = NULL; temp->rightChild = NULL;
    temp->character = character; temp->prec = prec;
    return temp;
}

treePointer makeBinTree() {
    int n = 0;
    char symbol;
    precedence token;

    /* postfix 입력을 스택을 사용해 바이너리 트리로 저장한다 */
    /* (leftchild(operand)) (parent(operator)) (rightchild(operand)) */
    while ((token = getToken(&symbol, &n)) != eos) {
        treePointer node = makeNode(symbol, token);

        if (token == operand) {
            /* 피연산자는 그냥 push */
            push(node);
        } else {
            if (token == bit_not) { 
                node->rightChild = pop();
            } else {
                node->rightChild = pop();
                node->leftChild = pop();
            }
            push(node);
        }
    }

    /* 모든 경우의 수 */
    printf("for all combinations of (a, b, c)...\n");
    for (int a = 1; a >= 0; a--) {
        for (int b = 1; b >= 0; b--) {
            for (int c = 1; c >= 0; c--) {
                int result = postorderEval(root, a, b, c);

                printf("(%c, %c, %c) is %s\n",
                       a ? 't' : 'f',
                       b ? 't' : 'f',
                       c ? 't' : 'f',
                       result ? "TRUE" : "FALSE");
            }
        }
    }
    return pop(); 
}

void push(treePointer item)
{ /* add an item to the global stack */
    if (top >= MAX_STACK_SIZE-1)
        stackFull(); /* final state */
    stack[++top] = item;
}

treePointer pop()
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
}

void inorder(treePointer ptr) {
    if(ptr) {
        inorder(ptr->leftChild);
        printf("%c", ptr->character);
        inorder(ptr->rightChild);
    }
}

int postorderEval(treePointer node, int a, int b, int c) {
    if (!node) return 0;

    if (!node->leftChild && !node->rightChild) {
        /* 터미널 노드면 operand */
        if (node->character == 'a') return a;
        if (node->character == 'b') return b;
        if (node->character == 'c') return c;
    }

    /* 재귀로 연산 수행 */
    /* left subtree->right subtree->parent */
    int leftVal = postorderEval(node->leftChild, a, b, c);
    int rightVal = postorderEval(node->rightChild, a, b, c);

    /* 논리연산 수행하고 리턴 */
    switch (node->prec) {
        case bit_not: return !rightVal;     
        case bit_and: return leftVal && rightVal;
        case bit_or:  return leftVal || rightVal;
        default: return 0;
    }
}
