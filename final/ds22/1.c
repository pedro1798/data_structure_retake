/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUCKET 11
#define SLOT_NUM 1

typedef struct element {
    char item[10];
    int key;
} element;

element *ht[MAX_BUCKET];

int h(int k) {
    return k % MAX_BUCKET;
}

/* 각 캐릭터의 아스키값 더하고 리턴 */
unsigned int stringToInt(char *key) {
    int number = 0;
    while (*key) 
        number += *key++;
    return number;
}

int count = 1;
element* search(int k) {
    int homeBucket, currentBucket;
    homeBucket = h(k);
    count = 1;

    for (currentBucket = homeBucket; 
        (ht[currentBucket] && (ht[currentBucket]->key != k));) {
        /* 발견 못 하면 다음 버킷 탐색 */
        currentBucket = (currentBucket + 1) % MAX_BUCKET;
        count++;
        if (currentBucket == homeBucket) 
            return NULL; 
    }
    if (ht[currentBucket] && ht[currentBucket]->key == k) 
        /* 무한 루프 방지 */
        return ht[currentBucket];

    count++;
    return NULL;
}

int insert(element *item) {
    int homeBucket = h(item->key);
    int currentBucket = homeBucket;

    while (ht[currentBucket] != NULL) {
        /* 이미 삽입하려는 아이템이 존재할 때 오류 반환 */
        if (ht[currentBucket]->key == item->key) {
            printf("\n[Error] Duplicate key found for item '%s' (key: %d)\n", item->item, item->key);
            return -1; 
        }
        currentBucket = (currentBucket + 1) % MAX_BUCKET; 
        /* 무한루프 방지 */
        if (currentBucket == homeBucket) {
            printf("Table Full! Cannot insert: %s\n", item->item);
            return 0; 
        }
    }

    /* ht[currentBucket] == NULL 인 빈 공간 발견하면 할당하고 종료 */
    ht[currentBucket] = item;
    return 1;
}

void printTable() {
    for (int i = 0; i < MAX_BUCKET; i++) {
        if (ht[i] != NULL) {
            printf("ht[%2d]: %-10s %d\n", i, ht[i]->item, ht[i]->key);
        } else {
            printf("ht[%2d]:      \n", i);
        }
    }
    printf("\n\n");
}

int main() {
    for (int i = 0; i < MAX_BUCKET; i++) {
        ht[i] = NULL;
    }

    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt\n");
        exit(EXIT_FAILURE);
    }

    char word[10];

    printf("input strings : " ); /* 출력 */

    while (fscanf(fp, "%9s", word) != EOF) { 
        printf("%s ", word); /* 출력 */
        element *temp = (element *)malloc(sizeof(*temp));
        
        strcpy(temp->item, word);
        temp->key = stringToInt(temp->item); 
        
        if (insert(temp) <= 0) {
            free(temp); 
        }
    }
    printf("\n\n%12s%10s\n", "item", "key");

    fclose(fp);

    printTable();

    char targ[10]; 
    printf("string to search >> ");
    if (scanf("%9s", targ) == 1) {
        int key = stringToInt(targ);
        element *result = search(key);

        if (result != NULL) {
            printf("item: %s, key: %d, the number of comparisons: %d\n",
                   result->item, result->key, count);
        } else {
            printf("it doesn't exist");
        }
    }

    for (int i = 0; i < MAX_BUCKET; i++) {
        if (ht[i] != NULL) {
            free(ht[i]);
            ht[i] = NULL;
        }
    }
    return 0;
}
