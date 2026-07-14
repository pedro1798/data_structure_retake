/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK_SIZE 100
#define MAX_EXPR_SIZE 80

#define MALLOC(p, s) \
    if (!((p) = malloc(s))) {\
        fprintf(stderr, "malloc failed\n");\
        exit(EXIT_FAILURE);\
    }

typedef struct node *treePointer;
typedef struct node {
    char data;
    treePointer leftChild, rightChild;
} node;

treePointer root;
treePointer stack[MAX_STACK_SIZE];
int top = -1;

typedef enum {lparen, rparen, plus, minus, times,
              divide, mod, eos, operand} precedence;

treePointer createNode(char data);
treePointer createBinTree();

void inorder(treePointer ptr);
void preorder(treePointer ptr);
void postorder(treePointer ptr);

void push (treePointer item);
treePointer pop();
treePointer stackEmpty();
void stackFull();
void stackFill(FILE *fp);

int main() {
    printf("the length of input string should be less than %d\n", MAX_EXPR_SIZE);
    FILE *fp = fopen("input.txt", "r");
    if (!fp) { fprintf(stderr, "file open failed"); exit(EXIT_FAILURE);}

    stackFill(fp);
    int read = 0; 

    printf("input string(postfix expression) : ");
    while (read<=top) {
        /* 읽은 순서대로 postfix 표현식 출력 */
        printf("%c", stack[read++]->data);
    }
    printf("\n");

    root = createBinTree();

    printf("creating its binary tree\n\n");

    printf("inorder traversal: "); 
    inorder(root); printf("\n");
    printf("preorder traversal: "); 
    preorder(root); printf("\n");
    printf("postorder traversal: "); 
    postorder(root); printf("\n");

    return 0;
}

treePointer createNode(char data) {
    treePointer temp;
    MALLOC(temp, sizeof(*temp));
    temp->data = data;
    temp->leftChild = NULL;
    temp->rightChild = NULL;
    return temp;
}

void stackFill(FILE *fp) {
    /* 파일 포인터에서 데이터 읽고 노드로 warpping해 push */
    char data; treePointer node;
    while (fscanf(fp, " %c", &data) != EOF) {
        node = createNode(data);
        push(node);
    }
    fclose(fp);
}

/* 중위순회하면 중위표현식으로 출력됨 */
treePointer createBinTree() {
    char data; 
    treePointer node, temp; 
    int cnt = 0;

    treePointer ptr = pop(); 
    /* 일단 루트 노드를 할당하고 rightChild, leftChild 순으로 할당 */
    node = ptr;

    while (top > -1) {
        temp = pop();
        if (!(cnt++ % 2)) {
            /* right operand 할당 */
            node->rightChild = temp;
        } else {
            /* left operand 할당 */
            node->leftChild = temp;
            node = node->leftChild;
        }
    }

    return ptr;
}

void inorder(treePointer ptr) {
    if(ptr) {
        inorder(ptr->leftChild);
        printf("%c", ptr->data);
        inorder(ptr->rightChild);
    }
}

void preorder(treePointer ptr) {
    if(ptr) {
        printf("%c", ptr->data);
        preorder(ptr->leftChild);
        preorder(ptr->rightChild);
    }
}

void postorder(treePointer ptr) {
    if(ptr) {
        postorder(ptr->leftChild);
        postorder(ptr->rightChild);
        printf("%c", ptr->data);
    }
}

void push(treePointer item) {
    if (top >= MAX_STACK_SIZE-1)
        stackFull(); /* final state */
    stack[++top] = item;
}

treePointer pop() {
    if (top == -1)
        return stackEmpty(); /* returns an error key */
    return stack[top--];
}

treePointer stackEmpty() {
    fprintf(stderr, "stack is empty, cannot delete element\n");
    exit(EXIT_FAILURE);
}

void stackFull() {
    fprintf(stderr, "stack is full, cannot add element\n");
    exit(EXIT_FAILURE);
}
