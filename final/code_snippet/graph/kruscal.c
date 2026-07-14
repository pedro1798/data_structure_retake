#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

// --- Union-Find (Disjoint Set) 자료구조 ---
int parent[MAX_VERTICES];

void set_init(int n) {
    for (int i = 0; i < n; i++) parent[i] = -1;
}

// 루트 노드를 찾는 함수 (사이클 판별용)
int set_find(int curr) {
    if (parent[curr] == -1) return curr; // 자기가 루트임
    while (parent[curr] != -1) curr = parent[curr];
    return curr;
}

// 두 집합을 하나로 합치는 함수
void set_union(int a, int b) {
    int root1 = set_find(a);
    int root2 = set_find(b);
    if (root1 != root2) parent[root1] = root2;
}


// --- 크루스칼 알고리즘 ---
// 간선 구조체
typedef struct Edge {
    int u, v, weight;
} Edge;

// qsort를 위한 오름차순 비교 함수
int compare(const void* a, const void* b) {
    Edge* x = (Edge*)a;
    Edge* y = (Edge*)b;
    return x->weight - y->weight;
}

// 크루스칼 실행
void kruskal(Edge edges[], int vertex_count, int edge_count) {
    int edge_accepted = 0; // 선택된 간선의 수
    int mst_weight = 0;    // 총 가중치
    int i = 0;

    // 1. 간선들을 가중치 오름차순으로 정렬
    qsort(edges, edge_count, sizeof(Edge), compare);
    set_init(vertex_count);

    printf("=== 크루스칼 알고리즘 과정 ===\n");
    // 2. MST는 항상 (정점 개수 - 1)개의 간선을 가짐
    while (edge_accepted < vertex_count - 1 && i < edge_count) {
        Edge e = edges[i];
        
        // 사이클이 발생하지 않는지 확인 (루트가 다르면 사이클 아님)
        if (set_find(e.u) != set_find(e.v)) {
            printf("간선 선택: (%d, %d) 가중치: %d\n", e.u, e.v, e.weight);
            edge_accepted++;
            mst_weight += e.weight;
            set_union(e.u, e.v); // 두 정점을 한 집합으로 합침
        }
        i++;
    }
    printf("최소 신장 트리 총 가중치: %d\n\n", mst_weight);
}

int main() {
    int vertex_count = 6;
    // (u, v, weight)
    Edge edges[] = {
        {0, 1, 4}, {0, 2, 2}, {1, 2, 1}, 
        {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, 
        {3, 4, 2}, {3, 5, 6}, {4, 5, 3}
    };
    int edge_count = sizeof(edges) / sizeof(edges[0]);

    kruskal(edges, vertex_count, edge_count);
    return 0;
}
