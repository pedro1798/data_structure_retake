#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 50 // 최대 정점 개수

// 인접 리스트의 노드 구조체
typedef struct GraphNode {
    int vertex;
    struct GraphNode* link;
} GraphNode;

// 그래프 구조체 (ADT 명세)
typedef struct Graph {
    bool active[MAX_VERTICES];         // 정점의 존재 여부 표시
    GraphNode* adj_list[MAX_VERTICES]; // 각 정점의 인접 리스트 포인터 배열
    int num_vertices;                  // 현재 그래프에 존재하는 정점의 개수
} Graph;

// 1. Graph Create() : 빈 그래프 반환
Graph* createGraph() {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->num_vertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->active[i] = false;
        g->adj_list[i] = NULL;
    }
    return g;
}

// 6. Boolean IsEmpty(graph) : 그래프가 비어있으면 TRUE, 아니면 FALSE
bool isEmpty(Graph* g) {
    return (g->num_vertices == 0);
}

// 2. Graph InsertVertex(graph, v) : 정점 v 삽입 (연결된 간선은 없는 상태)
void insertVertex(Graph* g, int v) {
    if (v < 0 || v >= MAX_VERTICES) {
        printf("정점 번호 오류 (0~%d)\n", MAX_VERTICES - 1);
        return;
    }
    if (g->active[v]) {
        printf("이미 존재하는 정점입니다: %d\n", v);
        return;
    }
    g->active[v] = true;
    g->num_vertices++;
}

// 3. Graph InsertEdge(graph, v1, v2) : v1과 v2 사이의 새로운 간선 삽입
void insertEdge(Graph* g, int v1, int v2) {
    if (!g->active[v1] || !g->active[v2]) {
        printf("존재하지 않는 정점이 포함되어 간선을 추가할 수 없습니다.\n");
        return;
    }

    // 무방향 그래프이므로 양쪽 정점의 인접 리스트에 모두 추가 (맨 앞에 삽입)
    GraphNode* node1 = (GraphNode*)malloc(sizeof(GraphNode));
    node1->vertex = v2;
    node1->link = g->adj_list[v1];
    g->adj_list[v1] = node1;

    GraphNode* node2 = (GraphNode*)malloc(sizeof(GraphNode));
    node2->vertex = v1;
    node2->link = g->adj_list[v2];
    g->adj_list[v2] = node2;
}

// 5. Graph DeleteEdge(graph, v1, v2) : 간선 (v1, v2) 삭제
void deleteEdge(Graph* g, int v1, int v2) {
    if (!g->active[v1] || !g->active[v2]) return;

    // v1의 리스트에서 v2 삭제
    GraphNode* curr = g->adj_list[v1];
    GraphNode* prev = NULL;
    while (curr != NULL && curr->vertex != v2) {
        prev = curr;
        curr = curr->link;
    }
    if (curr != NULL) { // 찾았으면 연결 끊고 메모리 해제
        if (prev == NULL) g->adj_list[v1] = curr->link;
        else prev->link = curr->link;
        free(curr);
    }

    // v2의 리스트에서 v1 삭제
    curr = g->adj_list[v2];
    prev = NULL;
    while (curr != NULL && curr->vertex != v1) {
        prev = curr;
        curr = curr->link;
    }
    if (curr != NULL) {
        if (prev == NULL) g->adj_list[v2] = curr->link;
        else prev->link = curr->link;
        free(curr);
    }
}

// 4. Graph DeleteVertex(graph, v) : 정점 v와 v에 연결된 모든 간선 삭제
void deleteVertex(Graph* g, int v) {
    if (!g->active[v]) return;

    // v의 인접 리스트를 순회하며 상대방 정점의 리스트에서도 v를 지움
    GraphNode* curr = g->adj_list[v];
    while (curr != NULL) {
        int adj_v = curr->vertex;
        
        // 상대방 정점(adj_v)의 리스트에서 v 노드 찾아 삭제
        GraphNode* adj_curr = g->adj_list[adj_v];
        GraphNode* adj_prev = NULL;
        while (adj_curr != NULL && adj_curr->vertex != v) {
            adj_prev = adj_curr;
            adj_curr = adj_curr->link;
        }
        if (adj_curr != NULL) {
            if (adj_prev == NULL) g->adj_list[adj_v] = adj_curr->link;
            else adj_prev->link = adj_curr->link;
            free(adj_curr);
        }

        // 현재 노드 삭제를 위해 임시 보관 후 다음으로 이동
        GraphNode* temp = curr;
        curr = curr->link;
        free(temp);
    }
    
    // v의 인접 리스트 초기화 및 정점 비활성화
    g->adj_list[v] = NULL;
    g->active[v] = false;
    g->num_vertices--;
}

// 7. List Adjacent(graph, v) : v와 인접한 모든 정점 반환 (C에서는 편의상 출력으로 대체)
void printAdjacent(Graph* g, int v) {
    if (!g->active[v]) {
        printf("정점 %d(은)는 존재하지 않습니다.\n", v);
        return;
    }
    printf("정점 %d의 인접 리스트: ", v);
    GraphNode* curr = g->adj_list[v];
    if (curr == NULL) {
        printf("(없음)");
    }
    while (curr != NULL) {
        printf("%d ", curr->vertex);
        curr = curr->link;
    }
    printf("\n");
}

// 메모리 해제 함수 (ADT 명세에는 없지만 C언어에서 메모리 누수 방지를 위해 필수)
void destroyGraph(Graph* g) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (g->active[i]) {
            GraphNode* curr = g->adj_list[i];
            while (curr != NULL) {
                GraphNode* temp = curr;
                curr = curr->link;
                free(temp);
            }
        }
    }
    free(g);
}

// 메인 함수 (테스트용)
int main() {
    Graph* g = createGraph();
    
    printf("초기 빈 그래프 여부: %s\n", isEmpty(g) ? "TRUE" : "FALSE");

    // 정점 0, 1, 2, 3 추가
    insertVertex(g, 0);
    insertVertex(g, 1);
    insertVertex(g, 2);
    insertVertex(g, 3);
    
    printf("정점 삽입 후 빈 그래프 여부: %s\n", isEmpty(g) ? "TRUE" : "FALSE");

    // 간선 추가 (0-1, 0-2, 1-2, 2-3)
    insertEdge(g, 0, 1);
    insertEdge(g, 0, 2);
    insertEdge(g, 1, 2);
    insertEdge(g, 2, 3);

    // 인접 리스트 확인
    printAdjacent(g, 0);
    printAdjacent(g, 2);

    // 간선 (0, 2) 삭제
    printf("\n-- 간선 (0, 2) 삭제 후 --\n");
    deleteEdge(g, 0, 2);
    printAdjacent(g, 0);
    printAdjacent(g, 2);

    // 정점 1 삭제 (1과 연결된 모든 간선 삭제됨)
    printf("\n-- 정점 1 삭제 후 --\n");
    deleteVertex(g, 1);
    printAdjacent(g, 0);
    printAdjacent(g, 2); // 1, 2 사이의 간선도 지워진 것을 확인 가능

    destroyGraph(g);
    return 0;
}
