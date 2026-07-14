#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10

typedef struct {
    int key;
} Data;

typedef struct Node {
    Data data;
    struct Node *next;
} Node;

typedef struct {
    Node *front;
    Node *rear;
} Queue;

void queue_init(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(Queue *q, Node *node) {
    node->next = NULL;
    if (q->rear == NULL) {
        q->front = node;
        q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
}

Node *dequeue(Queue *q) {
    if (q->front == NULL) return NULL;
    Node *node = q->front;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    return node;
}

int get_max_key(Data arr[], int n) {
    int max = arr[0].key;
    for (int i = 1; i < n; i++) {
        if (arr[i].key > max) max = arr[i].key;
    }
    return max;
}

void radix_sort(Data arr[], int n) {
    int max_key = get_max_key(arr, n);

    /* 구조체 배열 -> 연결리스트 변환 */
    Node *nodes = (Node *)malloc(sizeof(Node) * n);
    for (int i = 0; i < n; i++) {
        nodes[i].data = arr[i];
        nodes[i].next = (i < n - 1) ? &nodes[i + 1] : NULL;
    }
    Node *head = &nodes[0];

    Queue bucket[BUCKET_COUNT];

    for (int exp = 1; max_key / exp > 0; exp *= 10) {
        for (int i = 0; i < BUCKET_COUNT; i++) {
            queue_init(&bucket[i]);
        }

        /* 분배: 현재 자리수 기준으로 버킷에 enqueue */
        Node *cur = head;
        while (cur != NULL) {
            Node *next = cur->next;  // enqueue가 next를 덮어쓰므로 미리 저장
            int digit = (cur->data.key / exp) % 10;
            enqueue(&bucket[digit], cur);
            cur = next;
        }

        /* 수집: 버킷 0번부터 순서대로 이어붙임 */
        head = NULL;
        Node *tail = NULL;
        for (int i = 0; i < BUCKET_COUNT; i++) {
            Node *node = dequeue(&bucket[i]);
            while (node != NULL) {
                if (head == NULL) {
                    head = node;
                } else {
                    tail->next = node;
                }
                tail = node;
                node = dequeue(&bucket[i]);
            }
        }
        if (tail != NULL) {
            tail->next = NULL;
        }
    }

    /* 연결리스트 -> 구조체 배열 반영 */
    Node *cur = head;
    for (int i = 0; i < n; i++) {
        arr[i] = cur->data;
        cur = cur->next;
    }

    free(nodes);
}

int main(void) {
    Data arr[] = { {170}, {45}, {75}, {90}, {802}, {24}, {2}, {66} };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("정렬 전: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i].key);
    printf("\n");

    radix_sort(arr, n);

    printf("정렬 후: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i].key);
    printf("\n");

    return 0;
}
