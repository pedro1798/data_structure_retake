#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_CAPACITY 2 // 분할(Split) 동작을 쉽게 확인하기 위해 슬롯 크기를 2로 설정

// --- [1] 구조체 정의 ---
typedef struct {
    int local_depth;             // 지역 깊이 (d_l)
    int size;                    // 현재 버킷에 들어있는 데이터 개수
    int keys[BUCKET_CAPACITY];   // 실제 데이터가 저장되는 슬롯
} Bucket;

typedef struct {
    int global_depth;            // 전역 깊이 (d_g)
    int dir_size;                // 디렉터리 배열의 크기 (2^d_g)
    Bucket **buckets;            // 버킷 포인터들을 관리하는 이중 포인터 배열
} Directory;


// --- [2] 보조 함수 ---
// 새로운 버킷을 생성하고 초기화하는 함수
Bucket* create_bucket(int local_depth) {
    Bucket *new_bucket = (Bucket *)malloc(sizeof(Bucket));
    new_bucket->local_depth = local_depth;
    new_bucket->size = 0;
    return new_bucket;
}

// 키와 전역 깊이를 받아 해시 인덱스(LSB 기준)를 계산하는 함수
int get_hash(int key, int depth) {
    // (1 << depth) - 1 은 depth만큼의 오른쪽 비트를 1로 채운 마스크 (예: depth=2 -> 0011)
    return key & ((1 << depth) - 1);
}


// --- [3] ADT 주요 기능 ---
// 디렉터리 초기화
Directory* init_directory(int initial_depth) {
    Directory *dir = (Directory *)malloc(sizeof(Directory));
    dir->global_depth = initial_depth;
    dir->dir_size = 1 << initial_depth; // 2^initial_depth
    dir->buckets = (Bucket **)malloc(sizeof(Bucket *) * dir->dir_size);

    // 초기 버킷 할당 (모두 전역 깊이와 동일한 지역 깊이를 가짐)
    for (int i = 0; i < dir->dir_size; i++) {
        dir->buckets[i] = create_bucket(initial_depth);
    }
    return dir;
}

// 탐색 연산
int search(Directory *dir, int key) {
    int hash = get_hash(key, dir->global_depth);
    Bucket *b = dir->buckets[hash];

    for (int i = 0; i < b->size; i++) {
        if (b->keys[i] == key) {
            return 1; // 탐색 성공
        }
    }
    return 0; // 탐색 실패
}

// 삽입 연산 (더블링 및 스플릿 로직 포함)
void insert(Directory *dir, int key) {
    int hash = get_hash(key, dir->global_depth);
    Bucket *b = dir->buckets[hash];

    // 1. 중복 키 검사
    for (int i = 0; i < b->size; i++) {
        if (b->keys[i] == key) {
            printf("[Warning] 중복된 키입니다: %d\n", key);
            return;
        }
    }

    // 2. 버킷에 빈자리가 있다면 단순 삽입 후 종료
    if (b->size < BUCKET_CAPACITY) {
        b->keys[b->size++] = key;
        return;
    }

    // --- 3. 오버플로우 발생 --- //
    // 지역 깊이 == 전역 깊이인 경우에만 디렉터리 더블링 수행 (Phase 1)
    if (b->local_depth == dir->global_depth) {
        int old_size = dir->dir_size;
        dir->global_depth++;
        dir->dir_size = 1 << dir->global_depth;
        
        // 디렉터리 배열 2배로 재할당
        dir->buckets = (Bucket **)realloc(dir->buckets, sizeof(Bucket *) * dir->dir_size);
        
        // 새로 확장된 상위 절반 인덱스에 기존 버킷 포인터 복사 (얕은 복사)
        for (int i = old_size; i < dir->dir_size; i++) {
            dir->buckets[i] = dir->buckets[i - old_size];
        }
    }

    // 오버플로우 버킷 분할 (Phase 2)
    Bucket *new_b = create_bucket(b->local_depth + 1);
    b->local_depth++; // 기존 버킷도 지역 깊이 1 증가

    // 데이터 재배치를 위해 기존 버킷 데이터 백업 후 버킷 비우기
    int temp[BUCKET_CAPACITY];
    for (int i = 0; i < BUCKET_CAPACITY; i++) {
        temp[i] = b->keys[i];
    }
    b->size = 0;

    // 디렉터리 포인터 재연결
    // 방금 증가한 지역 깊이 위치의 비트가 1인 인덱스들을 찾아 새 버킷으로 덮어씀
    int mask = 1 << (b->local_depth - 1);
    for (int i = 0; i < dir->dir_size; i++) {
        if (dir->buckets[i] == b) { // 이 버킷을 가리키던 디렉터리 항목 중
            if ((i & mask) != 0) {  // 새로운 기준 비트가 1인 곳만
                dir->buckets[i] = new_b; // 포인터를 새 버킷으로 변경
            }
        }
    }

    // 백업해둔 기존 데이터들을 재배치 (비트 기준에 따라 b 또는 new_b로 분배)
    for (int i = 0; i < BUCKET_CAPACITY; i++) {
        int k = temp[i];
        if ((k & mask) != 0) {
            new_b->keys[new_b->size++] = k;
        } else {
            b->keys[b->size++] = k;
        }
    }

    // 방금 공간이 없어 실패했던 원래 키를 다시 삽입 시도
    // (재귀 호출을 통해 새로 분할된 버킷 중 올바른 곳으로 찾아 들어감)
    insert(dir, key);
}

// 해시 테이블 상태 출력 함수 (디버깅용)
void print_table(Directory *dir) {
    printf("\n=== 해시 테이블 상태 (Global Depth: %d) ===\n", dir->global_depth);
    for (int i = 0; i < dir->dir_size; i++) {
        // 인덱스를 2진수 비트 패턴과 함께 보여주면 디버깅에 유리함
        printf("Dir[%2d] -> Bucket(LD:%d) [ ", i, dir->buckets[i]->local_depth);
        for (int j = 0; j < dir->buckets[i]->size; j++) {
            printf("%d ", dir->buckets[i]->keys[j]);
        }
        printf("]\n");
    }
    printf("===========================================\n");
}


// --- [4] 메인 드라이버 테스트 ---
int main() {
    // 전역 깊이 1로 해시 테이블 초기화
    Directory *dir = init_directory(1);

    int keys_to_insert[] = {4, 12, 32, 16, 1, 5, 21};
    int n = sizeof(keys_to_insert) / sizeof(keys_to_insert[0]);

    for (int i = 0; i < n; i++) {
        printf("Insert: %d\n", keys_to_insert[i]);
        insert(dir, keys_to_insert[i]);
    }

    print_table(dir);

    // 탐색 테스트
    int search_target = 16;
    if (search(dir, search_target)) {
        printf("탐색 성공: 키 %d이(가) 존재합니다.\n", search_target);
    } else {
        printf("탐색 실패: 키 %d이(가) 없습니다.\n", search_target);
    }

    return 0;
}
