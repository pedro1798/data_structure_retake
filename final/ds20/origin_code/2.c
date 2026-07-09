/*
 * 2022117156 박상준
 *
 */

#include <stdio.h>
#include <stdlib.h>
#define MAX_STACK_SIZE 100

typedef struct element {
    int key;
} element;

element a[MAX_STACK_SIZE] = {0};
int link[MAX_STACK_SIZE] = {0};

int listMerge(element a[], int link[], int start1, int start2) {
    int last1, last2, lastResult = 0;

    for (last1 = start1, last2 = start2; 
         last1 && last2;) {
        if (a[last1].key <= a[last2].key) {
            link[lastResult] = last1;
            lastResult = last1; last1 = link[last1];
        } else {
            link[lastResult] = last2;
            lastResult = last2; last2 = link[last2];
        }
    }
    if (last1 == 0) link[lastResult] = last2;
    else link[lastResult] = last1;

    return link[0];
}

int rmergeSort(element a[], int link[], 
               int left, int right) {
    printf("rmergeSort<a, link, %d %d>\n", left, right);
    int mid;
    if (left >= right) {
        link[left] = 0;
        return left;
    }

    mid = (left + right) / 2;
    return listMerge(a, link,
                     rmergeSort(a, link, left, mid),
                     rmergeSort(a, link, mid+1, right));
}

void printArr(int n) {
    for (int i = 1; i <= n; i++) {
        printf("%3d ", a[i].key);
    }
    printf("\n");
}

void printLink(int n) {
    for (int i = 0; i < n; i++) printf("%3d ", link[i]);
}

void printSorted(int head, int link[]) {
    printf("<<<<<<<<<<<<<<<<<< Sorted List >>>>>>>>>>>>>>>>>>\n");
    int curr = head;
    while (curr != 0) {
        printf("%d ", a[curr].key);
        curr = link[curr];
    }
    printf("\n");
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt");
        exit(EXIT_FAILURE);
    }

    int n;
    fscanf(fp, "%d", &n);

    for (int i = 1; i <= n; i++) 
        fscanf(fp, "%d", &a[i].key);

    printf("<<<<<<<<<< starting from initial %d chains, >>>>>>>>>>>>\n", n);
    printf("<<<<<<<<<< each of which has one node >>>>>>>>>>>>\n");

    printf("    ");
    for (int i = 0; i < n; i++) 
        printf("[%2d]", i);
    printf("\n");

    printf("link: "); printLink(n); printf("\n");
    printf("   a:  - "); printArr(n); printf("\n");

    printf("\n<<<<<<<<<< executing recursive merge sort >>>>>>>>>>\n");
    int head = rmergeSort(a, link, 1, n);

    printSorted(head, link);

    fclose(fp);

    return 0;
}
