#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 7 // 정적 해시 테이블의 고정 크기 (충돌을 줄이기 위해 보통 소수 사용)

// --- [1] 구조체 정의 ---
// 체이닝(Chaining)을 위한 연결 리스트 노드
typedef struct Node {
    int key;
    struct Node* next;
} Node;

// 정적 해시 테이블 구조체 (크기가 고정된 포인터 배열)
typedef struct {
    Node* buckets[TABLE_SIZE];
} StaticHashTable;


// --- [2] 보조 함수 ---
// 해시 함수 (Division Method)
int hash_function(int key) {
    return key % TABLE_SIZE;
}

// 새 노드 동적 할당
Node* create_node(int key) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->key = key;
    new_node->next = NULL;
    return new_node;
}


// --- [3] ADT 주요 기능 (CRUD) ---
// 1. 해시 테이블 초기화
StaticHashTable* init_table() {
    StaticHashTable* ht = (StaticHashTable*)malloc(sizeof(StaticHashTable));
    for (int i = 0; i < TABLE_SIZE; i++) {
        ht->buckets[i] = NULL; // 모든 버킷을 빈 상태(NULL)로 초기화
    }
    return ht;
}

// 2. 삽입 (Insert) - 연결 리스트의 맨 앞에 삽입하는 방식 (O(1))
void insert(StaticHashTable* ht, int key) {
    int hash = hash_function(key);
    
    // 중복 키 검사 (선택 사항)
    Node* curr = ht->buckets[hash];
    while (curr != NULL) {
        if (curr->key == key) {
            printf("[Warning] 중복된 키입니다: %d\n", key);
            return;
        }
        curr = curr->next;
    }

    // 새 노드를 생성하고, 현재 버킷의 맨 앞에 끼워 넣음
    Node* new_node = create_node(key);
    new_node->next = ht->buckets[hash];
    ht->buckets[hash] = new_node;
}

// 3. 탐색 (Search)
Node* search(StaticHashTable* ht, int key) {
    int hash = hash_function(key);
    Node* curr = ht->buckets[hash];

    // 해당 버킷의 연결 리스트를 순회하며 탐색
    while (curr != NULL) {
        if (curr->key == key) {
            return curr; // 찾으면 해당 노드의 포인터 반환
        }
        curr = curr->next;
    }
    return NULL; // 못 찾으면 NULL 반환
}

// 4. 삭제 (Delete)
void delete_key(StaticHashTable* ht, int key) {
    int hash = hash_function(key);
    Node* curr = ht->buckets[hash];
    Node* prev = NULL;

    while (curr != NULL) {
        if (curr->key == key) {
            // 삭제할 노드가 맨 앞(머리)인 경우
            if (prev == NULL) {
                ht->buckets[hash] = curr->next;
            } 
            // 삭제할 노드가 중간이나 끝인 경우
            else {
                prev->next = curr->next;
            }
            free(curr);
            printf("키 %d(을)를 삭제했습니다.\n", key);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("[Error] 삭제 실패: 키 %d(이)가 존재하지 않습니다.\n", key);
}

// 5. 출력 (Print) - 테이블 전체 상태 확인용
void print_table(StaticHashTable* ht) {
    printf("\n=== Static Hash Table (Size: %d) ===\n", TABLE_SIZE);
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("Bucket[%2d] : ", i);
        Node* curr = ht->buckets[i];
        while (curr != NULL) {
            printf("[%d] -> ", curr->key);
            curr = curr->next;
        }
        printf("NULL\n");
    }
    printf("===================================\n\n");
}


// --- [4] 메모리 해제 ---
void destroy_table(StaticHashTable* ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* curr = ht->buckets[i];
        while (curr != NULL) {
            Node* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    free(ht);
}


// --- [5] 메인 드라이버 테스트 ---
int main() {
    // 윈도우 콘솔 한글 깨짐 방지
    system("chcp 65001");

    StaticHashTable* ht = init_table();

    // 1. 삽입 테스트
    int keys_to_insert[] = {12, 44, 13, 88, 23, 94, 11, 39, 20, 16, 5};
    int n = sizeof(keys_to_insert) / sizeof(keys_to_insert[0]);

    for (int i = 0; i < n; i++) {
        insert(ht, keys_to_insert[i]);
    }
    print_table(ht);

    // 2. 탐색 테스트
    int target = 88;
    if (search(ht, target) != NULL) {
        printf("탐색 성공: 키 %d(을)를 찾았습니다.\n", target);
    } else {
        printf("탐색 실패: 키 %d(이)가 없습니다.\n", target);
    }

    // 3. 삭제 테스트
    delete_key(ht, 88); // 리스트 중간 삭제
    delete_key(ht, 12); // 리스트 맨 앞 삭제
    delete_key(ht, 100); // 없는 키 삭제 시도
    
    print_table(ht);

    // 4. 종료 전 메모리 정리
    destroy_table(ht);

    return 0;
}
