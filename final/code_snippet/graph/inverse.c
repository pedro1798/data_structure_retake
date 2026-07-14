#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// --- [1] 구조체 정의 (인접 리스트) ---
// 연결 리스트의 노드 (간선 도착점)
typedef struct Node {
    int dest;
    struct Node* next;
} Node;

// 그래프 구조체 (정점의 개수와 인접 리스트 배열)
typedef struct Graph {
    int V;          // 정점의 개수
    Node** array;   // 각 정점의 연결 리스트(헤드 포인터) 배열
} Graph;


// --- [2] 보조 함수 ---
// 새로운 간선 노드 생성
Node* create_node(int dest) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->dest = dest;
    new_node->next = NULL;
    return new_node;
}

// 그래프 초기화 (정점 개수 V개)
Graph* create_graph(int V) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->V = V;
    graph->array = (Node**)malloc(V * sizeof(Node*));
    
    // 모든 인접 리스트를 NULL로 초기화
    for (int i = 0; i < V; i++) {
        graph->array[i] = NULL;
    }
    return graph;
}

// 간선 추가 (단방향 간선 src -> dest)
void add_edge(Graph* graph, int src, int dest) {
    // 새 노드를 생성하고 src의 연결 리스트 맨 앞에 삽입 (O(1))
    Node* new_node = create_node(dest);
    new_node->next = graph->array[src];
    graph->array[src] = new_node;
}

// 그래프 상태 출력 함수
void print_graph(Graph* graph) {
    for (int v = 0; v < graph->V; v++) {
        printf("정점 %d: ", v);
        Node* curr = graph->array[v];
        if (curr == NULL) {
            printf("NULL");
        }
        while (curr != NULL) {
            printf("-> %d ", curr->dest);
            curr = curr->next;
        }
        printf("\n");
    }
}


// --- [3] 핵심 로직: 그래프 뒤집기 (Inverse / Transpose) ---
// 원본 그래프를 받아 간선 방향이 반대인 새로운 그래프를 생성하여 반환합니다.
Graph* inverse_graph(Graph* original) {
    // 1. 원본과 동일한 정점 개수를 가진 새로운 그래프 생성
    Graph* inversed = create_graph(original->V);

    // 2. 원본 그래프의 모든 정점(0 ~ V-1)을 순회
    for (int v = 0; v < original->V; v++) {
        Node* curr = original->array[v];
        
        // 3. 해당 정점(v)에서 뻗어나가는 모든 간선들을 확인
        while (curr != NULL) {
            // 원본 간선: v -> curr->dest
            // 역방향 간선: curr->dest -> v
            
            // 방향을 뒤집어서 새 그래프에 간선 추가
            add_edge(inversed, curr->dest, v);
            
            curr = curr->next;
        }
    }
    
    return inversed; // 완성된 역방향 그래프 반환
}


// --- [4] 메인 드라이버 테스트 ---
int main() {
    // 윈도우 한글 깨짐 방지
    system("chcp 65001");

    int V = 5;
    Graph* g = create_graph(V);

    // 단방향 간선 추가
    // 0 -> 1, 0 -> 4
    add_edge(g, 0, 1);
    add_edge(g, 0, 4);
    // 1 -> 2, 1 -> 4
    add_edge(g, 1, 2);
    add_edge(g, 1, 4);
    // 2 -> 3
    add_edge(g, 2, 3);
    // 3 -> 0
    add_edge(g, 3, 0);
    // 4 -> 3
    add_edge(g, 4, 3);

    printf("=== 원본 그래프 (Original Graph) ===\n");
    print_graph(g);
    printf("\n");

    // 역방향 그래프 생성
    Graph* g_inv = inverse_graph(g);

    printf("=== 역방향 그래프 (Inversed / Transposed Graph) ===\n");
    print_graph(g_inv);
    printf("\n");

    return 0;
}
