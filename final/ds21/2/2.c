/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다. 
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_ARRAY_SIZE 100
#define R 10 

typedef struct element {
    int key;
} element;

element a[MAX_ARRAY_SIZE] = {(element){.key = 0}};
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

int pow_int(int base, int exp) {
    int result = 1;
    while (exp--) {
        result *= base;
    }
    return result;
}

int digit(element e, int i, int d, int r) {
    int k = (d - 1) - i;
    int divisor = pow_int(r, k);
    return (e.key / divisor) % r;
}

int radixSort(element a[], int link[], int d, int r, int n) {
    int *front = malloc(sizeof(int) * r);
    int *rear = malloc(sizeof(int) * r);
    int i, bin, current, first, last;

    first = 1;
    for (i = 1; i < n; i++) link[i] = i + 1;
    link[n] = 0;

    printf("******************** initial chain ********************\n");
    printList(a, link, first, n);

    int pass = 1; 

    for (i = d - 1; i >= 0; i--) {
        for (bin = 0; bin < r; bin++) front[bin] = 0; 

        for (current = first; current; current = link[current]) {
            bin = digit(a[current], i, d, r); 
            if (front[bin] == 0) front[bin] = current;
            else link[rear[bin]] = current;
            rear[bin] = current;
        }

        for (bin = 0; !front[bin]; bin++);
        first = front[bin]; last = rear[bin];

        for (bin++; bin < r; bin++) {
            if (front[bin]) {
                link[last] = front[bin]; last = rear[bin];
            }
        }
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
