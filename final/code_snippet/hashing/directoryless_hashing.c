#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_CAPACITY 2 // 분할을 쉽게 관찰하기 위해 2로 설정
#define INITIAL_N 4       // 초기 버킷 개수 (N)

// --- [1] 구조체 정의 ---
typedef struct Bucket {
    int size;
    int keys[BUCKET_CAPACITY];
    struct Bucket *overflow; // 오버플로우 발생 시 연결될 체인(임시 버킷)
} Bucket;

typedef struct {
    int N;             // 초기 버킷 개수
    int level;         // 현재 레벨 (i)
    int p;             // 분할 포인터 (Split Pointer)
    int total_buckets; // 현재 메모리에 존재하는 총 버킷 개수
    Bucket **buckets;  // 버킷 포인터들의 동적 배열 (디렉터리가 아님! 단순히 버킷들을 모아둔 1차원 배열)
} LinearHashTable;


// --- [2] 보조 함수 ---
// 새로운 버킷 생성
Bucket* create_bucket() {
    Bucket *b = (Bucket *)malloc(sizeof(Bucket));
    b->size = 0;
    b->overflow = NULL;
    return b;
}

// 선형 해싱의 진화하는 해시 함수 h_i(k)
int get_hash(int key, int level, int N) {
    // N * 2^level
    int divisor = N * (1 << level); 
    return key % divisor;
}


// --- [3] ADT 주요 기능 ---
// 선형 해싱 테이블 초기화
LinearHashTable* init_table() {
    LinearHashTable *ht = (LinearHashTable *)malloc(sizeof(LinearHashTable));
    ht->N = INITIAL_N;
    ht->level = 0;
    ht->p = 0;
    ht->total_buckets = INITIAL_N;
    
    // 초기 N개의 버킷 할당
    ht->buckets = (Bucket **)malloc(sizeof(Bucket *) * ht->total_buckets);
    for (int i = 0; i < ht->total_buckets; i++) {
        ht->buckets[i] = create_bucket();
    }
    return ht;
}

// 탐색 연산 (가장 중요: p와 비교하여 어느 레벨의 해시를 쓸지 결정)
int search(LinearHashTable *ht, int key) {
    // 1. 현재 레벨의 해시 함수 적용
    int hash = get_hash(key, ht->level, ht->N);

    // 2. 만약 해시값이 분할 포인터 p보다 작다면? -> 이미 쪼개진 버킷임!
    if (hash < ht->p) {
        // 다음 레벨(level + 1)의 해시 함수를 적용하여 진짜 주소를 찾음
        hash = get_hash(key, ht->level + 1, ht->N);
    }

    // 3. 해당 버킷과 그 오버플로우 체인들을 순회하며 탐색
    Bucket *curr = ht->buckets[hash];
    while (curr != NULL) {
        for (int i = 0; i < curr->size; i++) {
            if (curr->keys[i] == key) return 1; // 찾음
        }
        curr = curr->overflow;
    }
    return 0; // 없음
}

// 분할 포인터 p가 가리키는 버킷을 쪼개는 함수 (오버플로우 발생 시 호출됨)
void split_bucket(LinearHashTable *ht) {
    // 1. 배열 맨 끝에 새로운 버킷 하나 추가
    int new_bucket_idx = ht->total_buckets;
    ht->total_buckets++;
    ht->buckets = (Bucket **)realloc(ht->buckets, sizeof(Bucket *) * ht->total_buckets);
    ht->buckets[new_bucket_idx] = create_bucket();

    // 2. 쪼갤 대상은 '터진 버킷'이 아니라 'p가 가리키는 버킷'임
    int split_target = ht->p;
    Bucket *old_b = ht->buckets[split_target];
    Bucket *new_b = ht->buckets[new_bucket_idx];

    // 기존 데이터 임시 저장용 배열 (오버플로우 체인 포함)
    int temp_keys[100]; 
    int temp_count = 0;

    // 3. 분할 대상 버킷과 그 오버플로우 체인에 있는 모든 데이터를 긁어모음
    Bucket *curr = old_b;
    while (curr != NULL) {
        for (int i = 0; i < curr->size; i++) {
            temp_keys[temp_count++] = curr->keys[i];
        }
        Bucket *to_free = curr;
        curr = curr->overflow;
        if (to_free != old_b) free(to_free); // 체인 버킷은 메모리 해제
    }

    // 4. 버킷 초기화 (비우기)
    old_b->size = 0;
    old_b->overflow = NULL;

    // 5. 긁어모은 데이터들을 다음 레벨(level + 1) 해시 함수로 Re-hashing
    for (int i = 0; i < temp_count; i++) {
        int k = temp_keys[i];
        int h = get_hash(k, ht->level + 1, ht->N);

        // 다시 담기 (여기서는 재분배 중이므로 무조건 old_b 아니면 new_b로 감)
        Bucket *target = ht->buckets[h];
        if (target->size < BUCKET_CAPACITY) {
            target->keys[target->size++] = k;
        } else {
            // 재분배 중에도 운이 나빠 슬롯이 모자라면 임시 체인 생성
            Bucket *ovf = create_bucket();
            ovf->keys[ovf->size++] = k;
            ovf->overflow = target->overflow;
            target->overflow = ovf;
        }
    }

    // 6. 분할 포인터 p 전진 및 레벨업 체크
    ht->p++;
    // p가 현재 레벨의 전체 버킷 수(N * 2^level)에 도달하면 레벨업!
    if (ht->p == ht->N * (1 << ht->level)) {
        ht->level++;
        ht->p = 0; // p는 다시 0으로 초기화
    }
}

// 삽입 연산
void insert(LinearHashTable *ht, int key) {
    if (search(ht, key)) {
        printf("[Warning] 중복 키: %d\n", key);
        return;
    }

    int hash = get_hash(key, ht->level, ht->N);
    if (hash < ht->p) {
        hash = get_hash(key, ht->level + 1, ht->N);
    }

    Bucket *curr = ht->buckets[hash];
    
    // 버킷에 자리가 있으면 바로 삽입
    if (curr->size < BUCKET_CAPACITY) {
        curr->keys[curr->size++] = key;
        return;
    }

    // --- 오버플로우 발생! --- //
    // 1. 당장 자리가 없으니 오버플로우 체인을 만들어서라도 일단 데이터를 달아둠
    Bucket *new_node = create_bucket();
    new_node->keys[new_node->size++] = key;
    
    // 체인 맨 끝에 연결
    while (curr->overflow != NULL) {
        curr = curr->overflow;
    }
    curr->overflow = new_node;

    // 2. 오버플로우가 났으므로 시스템의 분할(Split) 메커니즘 가동
    // 주의: 방금 데이터가 넘친 hash 버킷이 쪼개지는 게 아니라, p가 가리키는 곳이 쪼개짐
    split_bucket(ht);
}

// 상태 출력 함수 (디버깅용)
void print_table(LinearHashTable *ht) {
    printf("\n=== Linear Hash Table (Level: %d, N: %d, Split Pointer p: %d) ===\n", ht->level, ht->N, ht->p);
    for (int i = 0; i < ht->total_buckets; i++) {
        if (i == ht->p) printf(" [p]-> "); // 분할 포인터 위치 표시
        else printf("       ");

        printf("Bucket[%2d] : [ ", i);
        Bucket *curr = ht->buckets[i];
        while (curr != NULL) {
            for (int j = 0; j < curr->size; j++) {
                printf("%d ", curr->keys[j]);
            }
            if (curr->overflow != NULL) printf("] -> OVF [ ");
            curr = curr->overflow;
        }
        printf("]\n");
    }
    printf("===================================================================\n\n");
}


// --- [4] 메인 드라이버 테스트 ---
int main() {
    LinearHashTable *ht = init_table();

    // 초기 상태에서 데이터 삽입
    int keys[] = {10, 20, 14, 15, 30, 25, 40}; 
    for (int i = 0; i < sizeof(keys)/sizeof(keys[0]); i++) {
        printf("Insert: %d\n", keys[i]);
        insert(ht, keys[i]);
        print_table(ht); // 매 단계마다 쪼개지는 과정(p의 이동) 관찰 가능
    }

    return 0;
}
