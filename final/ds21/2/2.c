/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다. 
 */

/* queue를 사용한 radix sort 
 * rear, front, link가 queue의 FIFO 성질 구현 
 * a[1:n] 
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_ARRAY_SIZE 100
#define R 10 

typedef struct element {
    int key;
} element;

element a[MAX_ARRAY_SIZE] = {(element){.key = 0}};

/* 각 노드(인덱스)가 다음으로 가리킬 노드의 인덱스를 저장하는 배열 
 * link[1] = 2라면 1번 데이터 다음 순서가 2번 데이터라는 뜻. 
 * 마지막 노드는 0을 가리켜서 끝을 맺는다.
 */
int link[MAX_ARRAY_SIZE] = {0};

void printList(element a[], int link[], int first, int n) {
    printf("        "); 
    for (int i = 1; i <= n; i++) {
        printf("[%2d] ", i);
    }
    printf("\n");

    printf("  link: ");
    for (int i = 1; i <= n; i++) {
        printf("%4d ", link[i]);
    }
    printf("\n");

    printf("     a: ");
    for (int i = 1; i <= n; i++) {
        printf("%4d ", a[i].key);
    }
    printf("\n");

    printf(" first: %4d\n\n", first);

    printf("result: ");
    for (int current = first; current != 0; current = link[current]) {
        printf("%4d ", a[current].key);
    }
    printf("\n\n");
}

void printQueues(int *front, int *rear, int r) {
    printf("        ");
    for (int i = 0; i < r; i++) {
        printf("[%2d] ", i);
    }
    printf("\n");

    printf("  rear: ");
    for (int i = 0; i < r; i++) {
        printf("%4d ", rear[i]);
    }
    printf("\n");

    printf(" front: ");
    for (int i = 0; i < r; i++) {
        printf("%4d ", front[i]);
    }
    printf("\n\n");
}

/* base^exp i.e. r^k */
int pow_int(int base, int exp) {
    int result = 1;
    while (exp--) {
        /* base 를 exp번 곱한 값 리턴 */ 
        result *= base;
    }
    return result;
}

/*
 * 기수 정렬은 1의 자리, 10의 자리, 100의 자리를 순서대로 보며 정렬
 * d는 전체 자릿수(예: 3자리), r은 진법(10진수이므로 10) 
 * 바깥쪽 루프가 i = d - 1부터 0으로 감소하며 돈다 
 * k는 0, 1, ..., d-1로 증가 
 */
int digit(element e, int i, int d, int r) {
    int k = (d - 1) - i;
    int divisor = pow_int(r, k);
    /* (e.key/r^k) (mod r) */
    return (e.key / divisor) % r;
}

/* d는 전체 자릿수(예: 3자리), r은 진법(10진수이므로 10) */
int radixSort(element a[], int link[], int d, int r, int n) {
    /* front와 rear 배열을 동적 할당하여 0번부터 9번까지 
     * 총 10개의 큐(Queue)를 만들고 정렬을 시작 */ 
    int *front = malloc(sizeof(int) * r);
    int *rear = malloc(sizeof(int) * r);

    int i, bin, current, first, last;

    printf("******************** initial chain ********************\n");
    /* ink[i] = i + 1을 통해 1번부터 n번까지 
     * 한 줄로 쭉 이어지는 최초의 연결 리스트를 구성. 
     * first = 1로 시작점도 설정.
     */
    first = 1;
    for (i = 1; i < n; i++) link[i] = i + 1;
    link[n] = 0;

    printList(a, link, first, n);

    int pass = 1; /* 출력용 변수 */ 

    /* Least Significant Digit 부터 radix sort */
    for (i = d - 1; i >= 0; i--) {
        /* 우선 정렬할 데이터 담을 배열 초기화 */
        for (bin = 0; bin < r; bin++) front[bin] = 0; 

        for (current = first; current; current = link[current]) {
            /* 현재 digit이 가리키는 정수 bin에 할당 */
            bin = digit(a[current], i, d, r); 
            /* 해당 bin에 대응하는 원소가 front에 없으면 우선 담는다 */
            if (front[bin] == 0) front[bin] = current;
            /* 해당 정수 버켓 가장 마지막 위치가 current를 가리키도록 (chaining) */
            else link[rear[bin]] = current;
            /* rear 업데이트 */
            rear[bin] = current;
        }

        /* 원소 있는 front 시작점에 bin 위치시킴 */
        for (bin = 0; !front[bin]; bin++); 
        first = front[bin]; last = rear[bin];

        /* bucket에 정렬된 각 자릿수의 마지막 값(last)를 
         * 그 다음 원소가 있는 버킷의 시작값을 가리키게 연결 
         */
        for (bin++; bin < r; bin++) {
            if (front[bin]) {
                link[last] = front[bin]; 
                last = rear[bin];
            }
        }
        /* last와 link[]에 들어가는 값은 '데이터(a)의 인덱스(a[1:n]) 
         * 환형 X 선형 last 0으로 매듭지어둠 
         */
        link[last] = 0;

        printf("************************* pass %d *************************\n", pass++);
        printList(a, link, first, n);
        printQueues(front, rear, r);
    }
    
    free(front);
    free(rear);

    return first;
}

int main() {
    /* 입력 */
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt\n");
        exit(EXIT_FAILURE);
    }

    int max_digit, n;
    fscanf(fp, "%d%d", &max_digit, &n);
    for (int i = 1; i <= n; i++) {
        fscanf(fp, "%d", &a[i].key);
    }
    fclose(fp);

    radixSort(a, link, max_digit, R, n);

    return 0;
}
