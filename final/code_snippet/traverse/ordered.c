#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct TreeNode {
    int key;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode *create_node(int key) {
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* 테스트용 BST 삽입 */
TreeNode *bst_insert(TreeNode *root, int key) {
    if (root == NULL) {
        return create_node(key);
    }
    if (key < root->key) {
        root->left = bst_insert(root->left, key);
    } else {
        root->right = bst_insert(root->right, key);
    }
    return root;
}

/* ---------------- 재귀 순회 ---------------- */

void preorder_recursive(TreeNode *root) {
    if (root == NULL) return;
    printf("%d ", root->key);       // 루트
    preorder_recursive(root->left);  // 왼쪽
    preorder_recursive(root->right); // 오른쪽
}

void inorder_recursive(TreeNode *root) {
    if (root == NULL) return;
    inorder_recursive(root->left);   // 왼쪽
    printf("%d ", root->key);       // 루트
    inorder_recursive(root->right);  // 오른쪽
}

void postorder_recursive(TreeNode *root) {
    if (root == NULL) return;
    postorder_recursive(root->left);  // 왼쪽
    postorder_recursive(root->right); // 오른쪽
    printf("%d ", root->key);        // 루트
}

/* ---------------- 스택 기반 반복 순회 ---------------- */

typedef struct {
    TreeNode *data[MAX_SIZE];
    int top;
} Stack;

void stack_init(Stack *s) { s->top = -1; }
int stack_is_empty(Stack *s) { return s->top == -1; }
void stack_push(Stack *s, TreeNode *node) { s->data[++(s->top)] = node; }
TreeNode *stack_pop(Stack *s) { return s->data[(s->top)--]; }
TreeNode *stack_peek(Stack *s) { return s->data[s->top]; }

/* Preorder (반복): 루트 방문 후 오른쪽, 왼쪽 순으로 push (왼쪽 먼저 pop되도록) */
void preorder_iterative(TreeNode *root) {
    if (root == NULL) return;

    Stack s;
    stack_init(&s);
    stack_push(&s, root);

    while (!stack_is_empty(&s)) {
        TreeNode *node = stack_pop(&s);
        printf("%d ", node->key);

        if (node->right != NULL) stack_push(&s, node->right);
        if (node->left != NULL) stack_push(&s, node->left);
    }
}

/* Inorder (반복): 왼쪽 끝까지 내려간 뒤 방문, 오른쪽으로 이동 */
void inorder_iterative(TreeNode *root) {
    Stack s;
    stack_init(&s);
    TreeNode *cur = root;

    while (cur != NULL || !stack_is_empty(&s)) {
        while (cur != NULL) {
            stack_push(&s, cur);
            cur = cur->left;
        }
        cur = stack_pop(&s);
        printf("%d ", cur->key);
        cur = cur->right;
    }
}

/* Postorder (반복): 두 개의 스택 사용
   s1에서 (루트, 오른쪽, 왼쪽) 순으로 pop하면서 s2에 push하면
   s2를 pop할 때 (왼쪽, 오른쪽, 루트) 순서가 됨 */
void postorder_iterative(TreeNode *root) {
    if (root == NULL) return;

    Stack s1, s2;
    stack_init(&s1);
    stack_init(&s2);
    stack_push(&s1, root);

    while (!stack_is_empty(&s1)) {
        TreeNode *node = stack_pop(&s1);
        stack_push(&s2, node);

        if (node->left != NULL) stack_push(&s1, node->left);
        if (node->right != NULL) stack_push(&s1, node->right);
    }

    while (!stack_is_empty(&s2)) {
        TreeNode *node = stack_pop(&s2);
        printf("%d ", node->key);
    }
}

void tree_free(TreeNode *root) {
    if (root == NULL) return;
    tree_free(root->left);
    tree_free(root->right);
    free(root);
}

int main(void) {
    TreeNode *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) {
        root = bst_insert(root, values[i]);
    }

    printf("Preorder (재귀):  ");
    preorder_recursive(root);
    printf("\n");

    printf("Inorder (재귀):   ");
    inorder_recursive(root);
    printf("\n");

    printf("Postorder (재귀): ");
    postorder_recursive(root);
    printf("\n\n");

    printf("Preorder (반복):  ");
    preorder_iterative(root);
    printf("\n");

    printf("Inorder (반복):   ");
    inorder_iterative(root);
    printf("\n");

    printf("Postorder (반복): ");
    postorder_iterative(root);
    printf("\n");

    tree_free(root);
    return 0;
}
