/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다. 
 */

#include <stdio.h>
#include <stdlib.h>
#define MAX_STACK_SIZE 100
#define SWAP(a, b, t) {\
    (t) = (a); (a) = (b); (b) = (t);\
}

typedef struct element {
    int key;
} element;
element  a[MAX_STACK_SIZE];
FILE *out;

void printArr(int n) {
    for (int i = 1; i <= n; i++)
        printf("%d ", a[i].key);
}

void adjust(element a[], int root, int n) {
    int child, rootkey;
    element temp;
    temp = a[root];
    rootkey = a[root].key;
    child = 2 * root;
    while (child <= n) {
        if ((child < n) &&
            (a[child].key < a[child+1].key))
            child++;
        if (rootkey > a[child].key)
            break;
        else {
            a[child / 2] = a[child];
            child *= 2;
        }
    }
    a[child/2] = temp;
}

void heapSort(element a[], int n) {
    int i, j;
    element temp;

    for (i = n/2; i > 0; i--) {
        adjust(a, i, n);
    }
    printf("<<<<<<<<<< executing heap sort  >>>>>>>>>>\n");
    printf("after initialization of max heap...\n");
    printArr(n); printf("\n\n");

    int k = 1;
    for (i = n-1; i > 0; i--) {
        SWAP(a[1], a[i+1], temp);
        adjust(a, 1, i);

        printf("step %2d: ", k++);
        printArr(n); printf("\n");

    }
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt");
        exit(EXIT_FAILURE);
    }
    out  = fopen("output.txt", "w");
    if (!out) {
        fprintf(stderr, "cannot open input.txt");
        exit(EXIT_FAILURE);
    }

    int n; fscanf(fp, "%d", &n);
    for (int i = 1; i <= n; i++) 
        fscanf(fp, "%d", &a[i].key);

    printf("<<<<<<<<<< Input List >>>>>>>>>>\n");
    printArr(n); printf("\n\n");
    

    heapSort(a, n);

    printf("\n<<<<<<<<<< Sorted List >>>>>>>>>>>>\n");
    printArr(n); printf("\n\n");
    for (int i = 1; i <=n; i++) {
        fprintf(out, "%d " , a[i].key);
    }
    
    fclose(fp);
    fclose(out);

    return 0;
}
