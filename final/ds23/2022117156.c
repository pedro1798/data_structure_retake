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

element *ht[MAX_BUCKET];

int randNum[MAX_BUCKET];

int h(int k) {
    return k % MAX_BUCKET;
}

int s(int i) {
    return randNum[i];
}

void generateRandomSequence() {
    int i = 1;
    while (i < MAX_BUCKET) {
        int num = rand() % (MAX_BUCKET - 1) + 1;
        
        int isDuplicate = 0;
        for (int j = 1; j < i; j++) {
            if (randNum[j] == num) {
                isDuplicate = 1;
                break;
            }
        }
        
        if (!isDuplicate) {
            randNum[i] = num;
            i++;
        }
    }
}

void insert(element *item) {
    int homeBucket = h(item->key);
    int currentBucket = homeBucket;

    if (ht[currentBucket] == NULL) {
        ht[currentBucket] = item;
        return;
    }
    
    if (ht[currentBucket]->key == item->key) {
        printf("Duplicate key exists!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 1; i < MAX_BUCKET; i++) {
        currentBucket = (homeBucket + s(i)) % MAX_BUCKET;
        
        if (ht[currentBucket] == NULL) {
            ht[currentBucket] = item;
            return;
        }
        if (ht[currentBucket]->key == item->key) {
            printf("Duplicate key exists!\n");
            exit(EXIT_FAILURE);
        }
    }

    printf("Table is full!\n");
    exit(EXIT_FAILURE);
}

element* search(int k, int *comparisons) {
    int homeBucket = h(k);
    int currentBucket = homeBucket;
    *comparisons = 1; 

    if (ht[currentBucket] != NULL && ht[currentBucket]->key == k) {
        return ht[currentBucket];
    } else if (ht[currentBucket] == NULL) {
        return NULL; 
    }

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
    for (int i = 0; i < MAX_BUCKET; i++) {
        ht[i] = NULL;
    }

    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt\n");
        exit(EXIT_FAILURE);
    }

    int input_keys[100];
    int count = 0;
    
    printf("key sequence from file : ");
    while (fscanf(fp, "%d", &input_keys[count]) != EOF) {
        printf("%3d", input_keys[count]); // 간격 맞춤
        count++;
    }
    printf("\n");
    fclose(fp);

    unsigned int seed;
    printf("input seed >> ");
    scanf("%u", &seed);
    printf("\n");
    
    srand(seed);

    generateRandomSequence();
    for (int i = 1; i < MAX_BUCKET; i++) {
        printf("randNum[%d] : %2d\n", i, randNum[i]);
    }
    printf("\n");

    for (int i = 0; i < count; i++) {
        element *temp = (element *)malloc(sizeof(element));
        temp->key = input_keys[i];
        insert(temp);
    }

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
            printf("key : %d, the number of comparisions : %d\n\n", result->key, comps);
        } else {
            printf("it doesn't exist!\n\n");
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
