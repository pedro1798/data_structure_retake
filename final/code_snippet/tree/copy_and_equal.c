#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// --- 구조체 정의 ---
typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
} Node;

// 새 노드 생성 보조 함수
Node* create_node(int key) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// =========================================================
// 1. 트리 복사 (Tree Copy)
// 원본 트리를 똑같이 복제하여 새로운 트리의 루트 포인터를 반환
// =========================================================
Node* copy_tree(Node* root) {
    // 1. Base Case: 원본 트리의 끝(NULL)에 도달하면 복사할 게 없으니 NULL 반환
    if (root == NULL) {
        return NULL;
    }

    // 2. 현재 노드를 똑같이 하나 새로 동적 할당 (전위 순회 방식)
    Node* new_node = create_node(root->key);

    // 3. 재귀적으로 왼쪽과 오른쪽 서브트리를 복사해서 새 노드의 양팔에 붙여줌
    new_node->left = copy_tree(root->left);
    new_node->right = copy_tree(root->right);

    // 4. 완성된 새 노드의 주소를 반환
    return new_node;
}


// =========================================================
// 2. 트리 비교 (Tree Equal)
// 두 트리가 구조적으로 완전히 동일하고 값도 같은지 검사 (1: 참, 0: 거짓)
// =========================================================
int equal_tree(Node* t1, Node* t2) {
    // 1. Base Case 1: 둘 다 동시에 NULL에 도달했다면 끝까지 똑같았다는 뜻이므로 참(1)
    if (t1 == NULL && t2 == NULL) {
        return 1;
    }
    
    // 2. Base Case 2: 둘 중 하나만 NULL이라면, 트리의 모양이 다르다는 뜻이므로 거짓(0)
    if (t1 == NULL || t2 == NULL) {
        return 0;
    }

    // 3. 재귀 단계: 
    // 현재 노드의 값이 같고 (AND)
    // 왼쪽 서브트리가 똑같이 생겼고 (AND)
    // 오른쪽 서브트리가 똑같이 생겼다면 최종적으로 참(1)!
    return (t1->key == t2->key) && 
           equal_tree(t1->left, t2->left) && 
           equal_tree(t1->right, t2->right);
}
// =========================================================


// --- 메인 드라이버 테스트 ---
int main() {
    // 원본 트리 (t1) 수동 생성:       10
    //                             /  \
    //                            5    20
    Node* t1 = create_node(10);
    t1->left = create_node(5);
    t1->right = create_node(20);

    // 1. 트리 복사 테스트
    Node* t2 = copy_tree(t1);

    // 2. 트리 비교 테스트
    if (equal_tree(t1, t2)) {
        printf("결과: t1과 t2는 완벽하게 동일한 트리입니다.\n");
    } else {
        printf("결과: t1과 t2는 다른 트리입니다.\n");
    }

    // 3. t2의 일부를 변형시킨 후 다시 비교
    printf("\nt2의 데이터를 변형합니다...\n");
    t2->right->key = 99; // 20을 99로 변경

    if (equal_tree(t1, t2)) {
        printf("결과: t1과 t2는 완벽하게 동일한 트리입니다.\n");
    } else {
        printf("결과: t1과 t2는 다른 트리입니다.\n"); // 이제 여기가 출력됨
    }

    return 0;
}
