/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 * 트리를 구성하고 inorder, preorder, postorder 로 출력하기 
 */
#include <stdio.h>
#include <stdlib.h>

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

treePointer createNode(char data);
treePointer createBinTree(treePointer left, treePointer parent, treePointer right);
void inorder(treePointer ptr);
void preorder(treePointer ptr);
void postorder(treePointer ptr);

int main() {
    printf("creating a binary tree\n\n");
    treePointer A = createNode('A');
    treePointer B = createNode('B');
    treePointer C = createNode('C');
    treePointer D = createNode('D');
    treePointer E = createNode('E');

    root = A;
    A = createBinTree(B, A, C);
    A = createBinTree(D, B, E);

    printf("three binary tree traversals\n");
    printf("inorder traversal    : "); inorder(root);
    printf("\n");

    printf("preorder traversal    : "); preorder(root);
    printf("\n");

    printf("postorder traversal    : "); postorder(root);
    printf("\n");
}

treePointer createNode(char data) {
    treePointer temp;
    MALLOC(temp, sizeof(*temp));
    temp->data = data;
    temp->leftChild = NULL;
    temp->rightChild = NULL;
    return temp;
}

treePointer createBinTree(treePointer left, treePointer parent, treePointer right) {
    parent->leftChild = left;
    parent->rightChild = right;    
    return parent;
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
