#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// --- [1] 구조체 정의 ---
typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
} Node;


// --- [2] 보조 함수 ---
// 새 노드 생성
Node* create_node(int key) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// 서브트리에서 가장 작은 값을 가진 노드 찾기 (삭제 연산에서 자식이 2개일 때 사용)
Node* find_min(Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}


// --- [3] ADT 주요 기능 ---
// 1. 삽입 (Insert) - 재귀적 구현
Node* insert(Node* root, int key) {
    // 트리가 비어있거나 단말(Leaf) 위치에 도달하면 새 노드 삽입
    if (root == NULL) {
        return create_node(key);
    }

    // BST 규칙: 작으면 왼쪽, 크면 오른쪽
    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    } else {
        printf("[Warning] 중복된 키 삽입 시도: %d\n", key);
    }
    
    return root;
}

// 2. 탐색 (Search) - 재귀적 구현
Node* search(Node* root, int key) {
    // 값을 찾았거나 트리의 끝에 도달(NULL)하면 반환
    if (root == NULL || root->key == key) {
        return root;
    }

    // 작으면 왼쪽, 크면 오른쪽 서브트리 탐색
    if (key < root->key) {
        return search(root->left, key);
    } else {
        return search(root->right, key);
    }
}

// 3. 삭제 (Delete) - 시험 단골 출제 파트!
Node* delete_node(Node* root, int key) {
    if (root == NULL) return root; // 트리가 비어있거나 키가 없음

    // 1단계: 삭제할 노드 찾기
    if (key < root->key) {
        root->left = delete_node(root->left, key);
    } else if (key > root->key) {
        root->right = delete_node(root->right, key);
    } 
    // 2단계: 삭제할 노드를 찾았을 때 (key == root->key)
    else {
        // 케이스 1 & 2: 자식이 없거나(Leaf), 하나만 있는 경우
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp; // 오른쪽 자식(또는 NULL)을 부모에게 연결
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp; // 왼쪽 자식을 부모에게 연결
        }

        // 케이스 3: 자식이 둘 다 있는 경우
        // 1) 오른쪽 서브트리에서 가장 작은 노드(후계자)를 찾음
        Node* temp = find_min(root->right);
        
        // 2) 후계자의 값을 삭제할 노드에 복사 (실제 노드를 지우는 대신 값만 덮어씀)
        root->key = temp->key;
        
        // 3) 값을 뺏어온 그 후계자 노드를 오른쪽 서브트리에서 삭제함
        root->right = delete_node(root->right, temp->key);
    }
    return root;
}

// 4. 순회 (Inorder Traversal) - 중위 순회 시 오름차순 정렬되어 출력됨
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

// 5. 메모리 해제 (트리 전체 삭제) - 후위 순회(Postorder) 방식 사용
void free_tree(Node* root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}


// --- [4] 메인 드라이버 테스트 ---
int main() {
    Node* root = NULL;

    // 데이터 삽입
    int keys[] = {50, 30, 20, 40, 70, 60, 80};
    for (int i = 0; i < sizeof(keys)/sizeof(keys[0]); i++) {
        root = insert(root, keys[i]);
    }

    printf("초기 트리 (중위 순회): ");
    inorder(root); // 20 30 40 50 60 70 80 출력되어야 정상
    printf("\n\n");

    // 탐색 테스트
    int target = 60;
    if (search(root, target) != NULL) {
        printf("탐색 성공: %d(을)를 찾았습니다.\n", target);
    } else {
        printf("탐색 실패: %d(이)가 없습니다.\n", target);
    }
    printf("\n");

    // 삭제 테스트 케이스
    printf("1. 단말 노드(20) 삭제\n");
    root = delete_node(root, 20);
    inorder(root); printf("\n\n");

    printf("2. 자식이 하나인 노드(30) 삭제 (20이 지워졌으므로 40만 자식으로 가짐)\n");
    root = delete_node(root, 30);
    inorder(root); printf("\n\n");

    printf("3. 자식이 둘인 노드(50) 삭제 (루트 노드)\n");
    root = delete_node(root, 50);
    inorder(root); printf("\n\n");

    // 메모리 정리
    free_tree(root);

    return 0;
}
