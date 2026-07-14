#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

typedef struct {
    int num_vertices;
    Node *adj_list[MAX_VERTICES];
    int visited[MAX_VERTICES];
} Graph;

Graph *graph_create(int n) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->num_vertices = n;
    for (int i = 0; i < n; i++) {
        g->adj_list[i] = NULL;
        g->visited[i] = 0;
    }
    return g;
}

Node *create_node(int v) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->vertex = v;
    node->next = NULL;
    return node;
}

/* 무방향 그래프 기준 (방향 그래프면 반대쪽 insert 제거) */
void graph_add_edge(Graph *g, int u, int v) {
    Node *node1 = create_node(v);
    node1->next = g->adj_list[u];
    g->adj_list[u] = node1;

    Node *node2 = create_node(u);
    node2->next = g->adj_list[v];
    g->adj_list[v] = node2;
}

void graph_reset_visited(Graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        g->visited[i] = 0;
    }
}

/* ---------------- 재귀 DFS ---------------- */

void dfs_recursive(Graph *g, int start) {
    g->visited[start] = 1;
    printf("%d ", start);

    Node *cur = g->adj_list[start];
    while (cur != NULL) {
        if (!g->visited[cur->vertex]) {
            dfs_recursive(g, cur->vertex);
        }
        cur = cur->next;
    }
}

/* ---------------- 스택 기반 반복 DFS ---------------- */

typedef struct {
    int data[MAX_VERTICES];
    int top;
} Stack;

void stack_init(Stack *s) {
    s->top = -1;
}

int stack_is_empty(Stack *s) {
    return s->top == -1;
}

void stack_push(Stack *s, int v) {
    s->data[++(s->top)] = v;
}

int stack_pop(Stack *s) {
    return s->data[(s->top)--];
}

void dfs_iterative(Graph *g, int start) {
    Stack s;
    stack_init(&s);
    stack_push(&s, start);

    while (!stack_is_empty(&s)) {
        int v = stack_pop(&s);

        if (!g->visited[v]) {
            g->visited[v] = 1;
            printf("%d ", v);

            /* 인접 노드를 스택에 push (방문 순서를 재귀와 맞추려면 역순 push) */
            Node *neighbors[MAX_VERTICES];
            int count = 0;
            for (Node *cur = g->adj_list[v]; cur != NULL; cur = cur->next) {
                neighbors[count++] = cur;
            }
            for (int i = count - 1; i >= 0; i--) {
                if (!g->visited[neighbors[i]->vertex]) {
                    stack_push(&s, neighbors[i]->vertex);
                }
            }
        }
    }
}

void graph_free(Graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        Node *cur = g->adj_list[i];
        while (cur != NULL) {
            Node *temp = cur;
            cur = cur->next;
            free(temp);
        }
    }
    free(g);
}

int main(void) {
    Graph *g = graph_create(6);

    graph_add_edge(g, 0, 1);
    graph_add_edge(g, 0, 2);
    graph_add_edge(g, 1, 3);
    graph_add_edge(g, 2, 4);
    graph_add_edge(g, 3, 5);
    graph_add_edge(g, 4, 5);

    printf("재귀 DFS (시작 정점 0): ");
    dfs_recursive(g, 0);
    printf("\n");

    graph_reset_visited(g);

    printf("반복 DFS (시작 정점 0): ");
    dfs_iterative(g, 0);
    printf("\n");

    graph_free(g);
    return 0;
}
