#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Heap;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void heap_init(Heap *h) {
    h->size = 0;
}

/* ---------------- Max-Heap ---------------- */

void max_heapify_up(Heap *h, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (h->data[idx] > h->data[parent]) {
            swap(&h->data[idx], &h->data[parent]);
            idx = parent;
        } else {
            break;
        }
    }
}

void max_heap_insert(Heap *h, int value) {
    if (h->size >= MAX_SIZE) {
        printf("힙이 가득 찼습니다.\n");
        return;
    }
    h->data[h->size] = value;
    max_heapify_up(h, h->size);
    h->size++;
}

void max_heapify_down(Heap *h, int idx) {
    while (1) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int largest = idx;

        if (left < h->size && h->data[left] > h->data[largest]) {
            largest = left;
        }
        if (right < h->size && h->data[right] > h->data[largest]) {
            largest = right;
        }
        if (largest == idx) {
            break;
        }
        swap(&h->data[idx], &h->data[largest]);
        idx = largest;
    }
}

int max_heap_extract(Heap *h) {
    if (h->size == 0) {
        printf("힙이 비어 있습니다.\n");
        return -1;
    }
    int top = h->data[0];
    h->size--;
    h->data[0] = h->data[h->size];
    max_heapify_down(h, 0);
    return top;
}

/* ---------------- Min-Heap ---------------- */

void min_heapify_up(Heap *h, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (h->data[idx] < h->data[parent]) {
            swap(&h->data[idx], &h->data[parent]);
            idx = parent;
        } else {
            break;
        }
    }
}

void min_heap_insert(Heap *h, int value) {
    if (h->size >= MAX_SIZE) {
        printf("힙이 가득 찼습니다.\n");
        return;
    }
    h->data[h->size] = value;
    min_heapify_up(h, h->size);
    h->size++;
}

void min_heapify_down(Heap *h, int idx) {
    while (1) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;

        if (left < h->size && h->data[left] < h->data[smallest]) {
            smallest = left;
        }
        if (right < h->size && h->data[right] < h->data[smallest]) {
            smallest = right;
        }
        if (smallest == idx) {
            break;
        }
        swap(&h->data[idx], &h->data[smallest]);
        idx = smallest;
    }
}

int min_heap_extract(Heap *h) {
    if (h->size == 0) {
        printf("힙이 비어 있습니다.\n");
        return -1;
    }
    int top = h->data[0];
    h->size--;
    h->data[0] = h->data[h->size];
    min_heapify_down(h, 0);
    return top;
}

/* ---------------- 테스트 ---------------- */

int main(void) {
    Heap maxh, minh;
    heap_init(&maxh);
    heap_init(&minh);

    int values[] = {5, 3, 8, 1, 9, 2, 7};
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) {
        max_heap_insert(&maxh, values[i]);
        min_heap_insert(&minh, values[i]);
    }

    printf("Max-Heap 추출 순서: ");
    while (maxh.size > 0) {
        printf("%d ", max_heap_extract(&maxh));
    }
    printf("\n");

    printf("Min-Heap 추출 순서: ");
    while (minh.size > 0) {
        printf("%d ", min_heap_extract(&minh));
    }
    printf("\n");

    return 0;
}
