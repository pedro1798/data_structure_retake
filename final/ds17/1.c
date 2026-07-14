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
    if (!g) { /* malloc error 처리 */
        fprintf(stderr, "graph creation failed\n");
        exit(EXIT_FAILURE);
    }
    /* 값 초기화 */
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
    /* 정점이 이미 존재하면 리턴 */
    if (g->active[v]) {
        return;
    }
    /* active 리스트로 정점의 유무를 결정 */
    g->active[v] = true;
    g->num_vertices++;
}

/* 그래프 g에 노드 v1, v2 사이 edge 생성 */
void insertEdge(char flag, Graph *g, int v1, int v2) {
    /* flag는 directed, undirected를 결정한다 */
    if (!g->active[v1] || !g->active[v2]) {
        /* 정점이 하나라도 없다면 리턴 */
        printf("정점이 존재하지 않습니다\n");
        return;
    }
    GraphNode *node1 = (GraphNode*)malloc(sizeof(GraphNode));
    GraphNode *node2 = (GraphNode*)malloc(sizeof(GraphNode));

    /* ::v1->v2:: */
    /* v2 노드를 node1에 할당 */
    node1->vertex = v2; 
    /* v1의 인접 리스트를 v2노드 뒤에 붙임 (v2->기존 v1 인접리스트) */
    node1->link = g->adj_list[v1]; 
    /* v2를 v1 인접 리스트 시작점으로 설정(i.e. v1->v2->...*/
    g->adj_list[v1] = node1;

    /* undirected면 v2->v2도 연결 */
    if (flag == 'u') {
        /* ::v2->v1:: */
        node2->vertex = v1;
        node2->link = g->adj_list[v2];
        g->adj_list[v2] = node2;
    } 
}

void destroyGraph(Graph*g) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (g->active[i]) { /* 노드가 존재하면 */
            /* 해당 노드 인접 리스트 포인터 할당 */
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

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open file\n");
        exit(EXIT_FAILURE);
    }

    char flag;
    int v, e;
    fscanf(fp, "%c%d%d", &flag, &v, &e);

    Graph *g = createGraph();

    int v1, v2;
    for (int i = 0; i < e; i++) {
       fscanf(fp, "%d%d", &v1, &v2); 
       insertVertex(g, v1);
       insertVertex(g, v2);
       insertEdge(flag, g, v1, v2); 
    }

    printf("<<<<<<<<<<< Adjacency List >>>>>>>>>>>\n");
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

    fclose(fp);
    destroyGraph(g);
    return 0;
}
