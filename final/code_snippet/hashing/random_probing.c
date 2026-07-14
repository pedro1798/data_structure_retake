#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define TABLE_SIZE 11 // 소수(Prime Number)를 사용하는 것이 충돌 최소화에 유리함

// --- [1] 구조체 및 상태 정의 ---
// 개방 주소법의 핵심: 슬롯의 상태를 3가지로 철저히 구분해야 함
typedef enum { 
    EMPTY,    // 한 번도 데이터가 들어온 적 없는 빈 공간
    OCCUPIED, // 현재 데이터가 사용 중인 공간
    DELETED   // 데이터가 있었는데 삭제된 공간 (Tombstone)
} SlotState;

typedef struct {
    int key;
    SlotState state;
} Bucket;

typedef struct {
    int size;
    Bucket *buckets;
    int *random_seq; // 1 ~ (size-1) 범위의 중복 없는 난수 시퀀스 배열 s(i)
} RandomProbingTable;


// --- [2] 보조 함수 ---
int hash_function(int key, int size) {
    return key % size;
}

// 중복 없는 난수 시퀀스 생성 함수
void generate_random_sequence(RandomProbingTable *ht) {
    for (int i = 1; i < ht->size; i++) {
        while (1) {
            int num = (rand() % (ht->size - 1)) + 1; // 1 ~ size-1
            bool is_duplicate = false;
            
            // 기존에 뽑은 난수들과 중복되는지 검사
            for (int j = 1; j < i; j++) {
                if (ht->random_seq[j] == num) {
                    is_duplicate = true;
                    break;
                }
            }
            
            if (!is_duplicate) {
                ht->random_seq[i] = num;
                break;
            }
        }
    }
}


// --- [3] ADT 주요 기능 ---
// 1. 테이블 초기화
RandomProbingTable* init_table(int size, unsigned int seed) {
    RandomProbingTable *ht = (RandomProbingTable *)malloc(sizeof(RandomProbingTable));
    ht->size = size;
    ht->buckets = (Bucket *)malloc(sizeof(Bucket) * size);
    ht->random_seq = (int *)malloc(sizeof(int) * size); // 인덱스 1부터 사용

    for (int i = 0; i < size; i++) {
        ht->buckets[i].state = EMPTY;
    }

    srand(seed);
    generate_random_sequence(ht);
    return ht;
}

// 2. 삽입 (Insert)
void insert(RandomProbingTable *ht, int key) {
    int home_bucket = hash_function(key, ht->size);
    int current_bucket = home_bucket;

    // 현재 슬롯이 사용 중(OCCUPIED)일 때만 탐사 진행 (EMPTY나 DELETED면 그 자리에 삽입)
    int i = 0; // 탐사 횟수
    while (ht->buckets[current_bucket].state == OCCUPIED) {
        if (ht->buckets[current_bucket].key == key) {
            printf("[Warning] 중복 키: %d\n", key);
            return;
        }

        i++;
        if (i >= ht->size) {
            printf("[Error] 해시 테이블이 가득 찼습니다. 삽입 불가: %d\n", key);
            return;
        }
        
        // 난수 탐사 공식: (h(k) + s(i)) % B
        current_bucket = (home_bucket + ht->random_seq[i]) % ht->size;
    }

    // 빈 공간(EMPTY)이거나 삭제된 공간(DELETED)을 찾았으므로 삽입
    ht->buckets[current_bucket].key = key;
    ht->buckets[current_bucket].state = OCCUPIED;
}

// 3. 탐색 (Search)
int search(RandomProbingTable *ht, int key, int *comparisons) {
    int home_bucket = hash_function(key, ht->size);
    int current_bucket = home_bucket;
    *comparisons = 0;

    int i = 0;
    // 탐사는 EMPTY를 만날 때까지만 진행 (DELETED를 만나면 멈추지 않고 계속 넘어감!)
    while (ht->buckets[current_bucket].state != EMPTY) {
        (*comparisons)++;
        
        // 사용 중인 공간이고 키가 일치하면 탐색 성공
        if (ht->buckets[current_bucket].state == OCCUPIED && ht->buckets[current_bucket].key == key) {
            return current_bucket; // 찾은 인덱스 반환
        }

        i++;
        if (i >= ht->size) break; // 한 바퀴 다 돎

        current_bucket = (home_bucket + ht->random_seq[i]) % ht->size;
    }

    // EMPTY를 만나면 찾으려는 데이터가 애초에 이 경로로 온 적이 없다는 뜻
    (*comparisons)++; // EMPTY를 확인한 것도 비교 1회로 간주
    return -1; // 탐색 실패
}

// 4. 삭제 (Delete)
void delete_key(RandomProbingTable *ht, int key) {
    int dummy_comp;
    int target_idx = search(ht, key, &dummy_comp);

    if (target_idx != -1) {
        // 물리적으로 메모리를 지우는 게 아니라, 상태만 DELETED로 변경 (Tombstone)
        ht->buckets[target_idx].state = DELETED;
        printf("키 %d(을)를 삭제했습니다. (인덱스: %d)\n", key, target_idx);
    } else {
        printf("[Error] 삭제 실패: 키 %d(이)가 없습니다.\n", key);
    }
}

// 5. 출력 (Print)
void print_table(RandomProbingTable *ht) {
    printf("\n=== Random Probing Hash Table ===\n");
    for (int i = 0; i < ht->size; i++) {
        printf("Bucket[%2d] : ", i);
        if (ht->buckets[i].state == OCCUPIED) {
            printf("%d\n", ht->buckets[i].key);
        } else if (ht->buckets[i].state == DELETED) {
            printf("[ DELETED ]\n");
        } else {
            printf("[  EMPTY  ]\n");
        }
    }
    printf("=================================\n\n");
}


// --- [4] 메인 드라이버 테스트 ---
int main() {
    system("chcp 65001");

    // 크기 11, 시드값 42로 초기화
    RandomProbingTable *ht = init_table(TABLE_SIZE, 42);

    // 난수 시퀀스 출력 (확인용)
    printf("Random Sequence s(i): ");
    for(int i = 1; i < ht->size; i++) {
        printf("%d ", ht->random_seq[i]);
    }
    printf("\n");

    int keys[] = {22, 33, 44, 55, 66};
    for (int i = 0; i < 5; i++) {
        insert(ht, keys[i]);
    }
    print_table(ht);

    delete_key(ht, 44);
    print_table(ht);

    int comps = 0;
    if (search(ht, 66, &comps) != -1) {
        printf("66 탐색 성공 (비교 횟수: %d)\n", comps);
    }

    // 메모리 해제
    free(ht->buckets);
    free(ht->random_seq);
    free(ht);

    return 0;
}
