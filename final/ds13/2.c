/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 100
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
treePointer queue[MAX_QUEUE_SIZE];

treePointer createNode(char data);
treePointer createComBinTree(FILE*);

void insert(treePointer *pRoot, treePointer pNode);
void inorder(treePointer ptr);
void preorder(treePointer ptr);
void postorder(treePointer ptr);

void addq(treePointer item);
treePointer deleteq();
void queueFull();
treePointer queueEmpty();
treePointer getFront();

int rear = -1;
int front = -1;

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) { fprintf(stderr, "file open failed"); exit(EXIT_FAILURE);}
    root = createComBinTree(fp);

    printf("creating a complete binary tree\n\n");
    
    printf("three binary tree traversals\n");

    printf("inorder traversal: "); 
    inorder(root); printf("\n");
    printf("preorder traversal: "); 
    preorder(root); printf("\n");
    printf("postorder traversal: "); 
    postorder(root); printf("\n");

    fclose(fp);

    return 0;
}

void insert(treePointer *pRoot, treePointer pNode) {
 /* 큐가 비었다면 노드를 루트로 할당하고 리턴 */
 if(*pRoot == NULL) {
     *pRoot = pNode;
 } else {
    /* 먼저 들어온 노드가 좌우 자식을 가지면 pop */
    treePointer front = getFront(); 
    if (front->leftChild == NULL) 
        front->leftChild = pNode;
    else if (front->rightChild == NULL) {
        front->rightChild = pNode;
        deleteq();
    }
 }
 addq(pNode);
}

treePointer createNode(char data) {
    treePointer temp;
    MALLOC(temp, sizeof(*temp));
    temp->data = data;
    temp->leftChild = NULL;
    temp->rightChild = NULL;
    return temp;
}

/* 데이터를 읽어서 createNode()로 노트 만들어 insert()로 루트에 insert */
treePointer createComBinTree(FILE *fp) {
    char data;
    while (fscanf(fp, " %c", &data) != EOF) {
        treePointer node = createNode(data); 
        insert(&root, node);
    }
    return root;
}

treePointer getFront() {
    return (queue[front+1] != NULL) ? queue[front+1] : NULL;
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

void addq(treePointer item) {
    if (rear == MAX_QUEUE_SIZE - 1)
        queueFull(); 
    queue[++rear] = item;
}

treePointer deleteq() {
    if (front == rear)
        return queueEmpty(); 
    return queue[++front]; 
}

void queueFull() { 
    fprintf(stderr, "queue is full\n");
    exit(EXIT_FAILURE);
}

treePointer queueEmpty() {
    fprintf(stderr, "queue is full\n");
    exit(EXIT_FAILURE);
}
