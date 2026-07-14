/*
 * 2022117156 박상준 
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_BUCKET 8

typedef struct element {
    int key;
} element;

// ① 해시테이블(ht)을 element* 타입의 구조체포인터 배열의 전역변수로 선언
element *ht[MAX_BUCKET];

// 난수 시퀀스를 저장할 전역변수 배열 (1 ~ b-1 인덱스 사용)
int randNum[MAX_BUCKET];

// 해시 함수 정의
int h(int k) {
    return k % MAX_BUCKET;
}

// 난수 탐사 함수 정의
int s(int i) {
    return randNum[i];
}

// 중복 없는 난수 시퀀스 생성 함수 (③번 조건)
void generateRandomSequence() {
    int i = 1;
    while (i < MAX_BUCKET) {
        int num = rand() % (MAX_BUCKET - 1) + 1; // 1 ~ b-1 사이의 난수
        
        // 중복 검사
        int isDuplicate = 0;
        for (int j = 1; j < i; j++) {
            if (randNum[j] == num) {
                isDuplicate = 1;
                break;
            }
        }
        
        // 중복이 아닐 경우에만 배열에 저장
        if (!isDuplicate) {
            randNum[i] = num;
            i++;
        }
    }
}

// insert 함수 정의 (④번 조건)
void insert(element *item) {
    int homeBucket = h(item->key);
    int currentBucket = homeBucket;

    // 빈자리인 경우 바로 삽입
    if (ht[currentBucket] == NULL) {
        ht[currentBucket] = item;
        return;
    }
    
    // 중복 키 예외 처리
    if (ht[currentBucket]->key == item->key) {
        printf("Duplicate key exists!\n");
        exit(EXIT_FAILURE);
    }

    // Random Probing (충돌 시 난수 시퀀스를 사용하여 탐사)
    for (int i = 1; i < MAX_BUCKET; i++) {
        currentBucket = (homeBucket + s(i)) % MAX_BUCKET;
        
        if (ht[currentBucket] == NULL) {
            /* 탐사중 빈 칸 발견 */
            ht[currentBucket] = item;
            return;
        }
        if (ht[currentBucket]->key == item->key) {
            /* 탐사중 삽입하려는 키(중복) 발견 */
            printf("Duplicate key exists!\n");
            exit(EXIT_FAILURE);
        }
    }

    // 모든 버킷을 탐사했는데도 자리가 없으면 에러 종료
    printf("Table is full!\n");
    exit(EXIT_FAILURE);
}

// search 함수 정의 (⑥번 조건)
element* search(int k, int *comparisons) {
    int homeBucket = h(k);
    int currentBucket = homeBucket;
    *comparisons = 1; // 최초 homeBucket 검사

    if (ht[currentBucket] != NULL && ht[currentBucket]->key == k) {
        /* 현재 보는 버켓이 빈 칸이 아니고 찾는 키가 맞다면 */
        return ht[currentBucket];
    } else if (ht[currentBucket] == NULL) {
        /* 다음 랜덤 값 더한 인덱스에 값이 존재하려면 
         * 지금 인덱스에도 존재해야함 
         * (삭제 구현했다면 tombstone이라도 있어야 함)
         */
        return NULL; 
    }

    // Random Probing 탐사
    for (int i = 1; i < MAX_BUCKET; i++) {
        currentBucket = (homeBucket + s(i)) % MAX_BUCKET;
        (*comparisons)++;
        
        if (ht[currentBucket] != NULL && ht[currentBucket]->key == k) {
            return ht[currentBucket];
        } else if (ht[currentBucket] == NULL) {
            return NULL;
        }
    }

    return NULL;
}

int main() {
    // ① 초기화
    for (int i = 0; i < MAX_BUCKET; i++) {
        ht[i] = NULL;
    }

    // 입력 파일 열기
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt\n");
        exit(EXIT_FAILURE);
    }

    // 파일에서 데이터 읽기 및 화면 출력
    int input_keys[100];
    int count = 0;
    
    printf("key sequence from file : ");
    while (fscanf(fp, "%d", &input_keys[count]) != EOF) {
        printf("%3d", input_keys[count]); // 간격 맞춤
        count++;
    }
    printf("\n");
    fclose(fp);

    // ② 사용자로부터 seed 입력받기
    unsigned int seed;
    printf("input seed >> ");
    scanf("%u", &seed);
    printf("\n");
    
    srand(seed);

    // ③ 난수 시퀀스 생성 및 배열에 저장 후 출력
    generateRandomSequence();
    for (int i = 1; i < MAX_BUCKET; i++) {
        printf("randNum[%d] : %2d\n", i, randNum[i]);
    }
    printf("\n");

    // ④ 동적 할당하여 해시 테이블에 삽입
    for (int i = 0; i < count; i++) {
        element *temp = (element *)malloc(sizeof(element));
        temp->key = input_keys[i];
        insert(temp);
    }

    // ⑤ 해시테이블 출력 (실행결과 텍스트 포맷 완벽 준수)
    printf("         key\n");
    for (int i = 0; i < MAX_BUCKET; i++) {
        printf("ht[%2d] : ", i);
        if (ht[i] != NULL) {
            printf("%3d\n", ht[i]->key);
        } else {
            printf("\n");
        }
    }
    printf("\n");

    // ⑥ 키 탐색 루프
    int target_key;
    while (1) {
        printf("input 0 to quit\n");
        printf("key to search >> ");
        scanf("%d", &target_key);
        
        if (target_key == 0) {
            break;
        }

        int comps = 0;
        element *result = search(target_key, &comps);

        if (result != NULL) {
            // 오타(comparisions) 그대로 반영
            printf("key : %d, the number of comparisions : %d\n\n", result->key, comps);
        } else {
            // 오타(dosen't) 그대로 반영
            printf("it dosen't exist!\n\n");
        }
    }

    // 메모리 해제
    for (int i = 0; i < MAX_BUCKET; i++) {
        if (ht[i] != NULL) {
            free(ht[i]);
            ht[i] = NULL;
        }
    }

    return 0;
}
