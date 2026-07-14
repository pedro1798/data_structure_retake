#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_VERTICES 100
#define INF 9999L

// 2차원 인접 행렬 그래프 구조체
typedef struct GraphType {
    int n; // 정점의 개수
    int weight[MAX_VERTICES][MAX_VERTICES];
} GraphType;

// 현재까지 트리에 포함되지 않은 정점 중, 트리와 가장 가까운 정점을 찾는 함수
int get_min_vertex(int n, int dist[], int selected[]) {
    int min = INF;
    int min_idx = -1;
    for (int i = 0; i < n; i++) {
        if (!selected[i] && dist[i] < min) {
            min = dist[i];
            min_idx = i;
        }
    }
    return min_idx;
}

// 프림 실행
void prim(GraphType* g, int start) {
    int selected[MAX_VERTICES] = { 0 }; // 방문 여부 (트리 포함 여부)
    int dist[MAX_VERTICES];             // 트리로부터 각 정점까지의 최단 거리
    int mst_weight = 0;

    // 1. 초기화 (모든 거리를 무한대로)
    for (int i = 0; i < g->n; i++) {
        dist[i] = INF;
    }
    
    // 2. 시작 정점 설정 (거리를 0으로 만들어 제일 먼저 선택되게 함)
    dist[start] = 0;

    printf("=== 프림 알고리즘 과정 ===\n");
    // 정점 수만큼 반복
    for (int i = 0; i < g->n; i++) {
        // 3. 트리와 가장 가까운 인접 정점(u) 선택
        int u = get_min_vertex(g->n, dist, selected);
        selected[u] = 1; // 트리에 편입
        
        // 시작 노드가 아닐 때만 로그 및 가중치 합산 (첫 노드는 간선이 아님)
        if (dist[u] != 0) {
            printf("정점 %d 편입 (가중치: %d)\n", u, dist[u]);
            mst_weight += dist[u];
        } else {
            printf("시작 정점: %d\n", u);
        }

        // 4. 새로 편입된 정점 u를 기준으로, 인접한 정점들의 dist 값을 갱신
        for (int v = 0; v < g->n; v++) {
            // 트리에 없고, u와 연결되어 있으며, 기존 거리보다 더 가깝다면 갱신
            if (g->weight[u][v] != INF && !selected[v] && g->weight[u][v] < dist[v]) {
                dist[v] = g->weight[u][v];
            }
        }
    }
    printf("최소 신장 트리 총 가중치: %d\n", mst_weight);
}

int main() {
    GraphType g = { 6, {
        // 0    1    2    3    4    5
        { 0,   4,   2, INF, INF, INF }, // 0
        { 4,   0,   1,   5, INF, INF }, // 1
        { 2,   1,   0,   8,  10, INF }, // 2
        {INF,  5,   8,   0,   2,   6 }, // 3
        {INF, INF, 10,   2,   0,   3 }, // 4
        {INF, INF, INF,  6,   3,   0 }  // 5
    }};

    prim(&g, 0); // 0번 정점에서 시작
    return 0;
}
