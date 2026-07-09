/*
 * 2022117156 박상준 
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다. 
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

/* 인접 리스트 노드 구조체 */
typedef struct GraphNode {
    int vertex;
    struct GraphNode *link;
} GraphNode;

typedef struct Graph {
    /* 정점의 존재 여부 */
    bool active[MAX_VERTICES]; 
    GraphNode *adj_list[MAX_VERTICES];
    int num_vertices;
} Graph;

Graph* createGraph() {
    Graph *g = (Graph*)malloc(sizeof(Graph));
    if (!g) {
        fprintf(stderr, "graph creation failed\n");
        exit(EXIT_FAILURE);
    }
    g->num_vertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->active[i] = false;
        g->adj_list[i] = NULL;
    }
    return g;
}

bool isEmpty(Graph *g) {
    return (g->num_vertices == 0);
}

/* 그래프에 정점만 삽입 
 * 연결된 간선은 없는 상태 */
void insertVertex(Graph* g, int v) {
    if (v < 0 || v > MAX_VERTICES) {
        printf("정점 번호 오류");
        return;
    }
    if (g->active[v]) {
        return;
    }
    g->active[v] = true;
    g->num_vertices++;
}

/* 그래프 g에 노드 v1, v2 사이 edge 생성 */
void insertEdge(Graph *g, int v1, int v2) {
    if (!g->active[v1] || !g->active[v2]) {
        printf("정점이 존재하지 않습니다\n");
        return;
    }
    GraphNode *node1 = (GraphNode*)malloc(sizeof(GraphNode));
    GraphNode *node2 = (GraphNode*)malloc(sizeof(GraphNode));

    /* ::v1->v2:: */
    /* v2 노드를 node1에 할당 */
    node1->vertex = v2; 
    /* v2는 노드를 v1 인접 리스트 앞에 추가(v1->v2) */ 
    node1->link = g->adj_list[v1]; 
    /* v2이 맨 앞에 추가된 인접 리스트를 다시 v1에 할당 */
    g->adj_list[v1] = node1;

    node2->vertex = v1;
    node2->link = g->adj_list[v2];
    g->adj_list[v2] = node2;
}

void destroyGraph(Graph*g) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (g->active[i]) {
            GraphNode* curr = g->adj_list[i];
            while (curr) {
                GraphNode *temp = curr;
                curr = curr->link;
                free(temp);
            }
        }
    }
    free(g);
}

short int visited[MAX_VERTICES];
int cnt = 0;

void printGraph(Graph *g) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (g->active[i]) {
            printf("adjList[%d] : ", i);
            GraphNode* curr = g->adj_list[i];
            while (curr) {
                printf("%d ", curr->vertex);     
                curr = curr->link;
            }
            printf("\n");
        }
    }
}

void dfs(Graph *g, int v) {
    GraphNode *w;
    visited[v] = true;
    printf("%d ", v);
    for (w = g->adj_list[v]; w; w = w->link) {
        if (!visited[w->vertex])
            dfs(g, w->vertex);
    }
}
int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open file\n");
        exit(EXIT_FAILURE);
    }

    int v, e;
    fscanf(fp, "%d%d", &v, &e);

    Graph *g = createGraph();

    int v1, v2;
    for (int i = 0; i < e; i++) {
       fscanf(fp, "%d%d", &v1, &v2); 
       insertVertex(g, v1);
       insertVertex(g, v2);
       insertEdge(g, v1, v2); 
    }

    printf("<<<<<<<<<<< Adjacency List >>>>>>>>>>>\n");
    printGraph(g);

    printf("\n");
    printf("<<<<<<<<<<< Depth First Seach >>>>>>>>>\n");

    for (int i = 0; i < MAX_VERTICES; i++) {
        if (g->active[i]) {
            for (int j = 0; j < MAX_VERTICES; j++) visited[j] = false;
            printf("dfs<%d> : ", i);
            dfs(g, i);
            printf("\n");
        }
    }

    fclose(fp);
    destroyGraph(g);
    return 0;
}
