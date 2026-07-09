/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define MAX_STACK_SIZE 100
#define TRUE 1
#define FALSE 0

typedef struct {
    short int row;
    short int col;
    short int dir;
} element;

typedef struct {
    short int vert;
    short int horiz;
} offsets;

int maze[12][12]; 
int mark[12][12];
offsets move[8] = { {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1} };
element stack[MAX_STACK_SIZE];
int EXIT_ROW, EXIT_COL;

int top = -1;

void push (element item);
element pop();
element stackEmpty();
void stackFull();
void path();

int main() {
    FILE *fp = fopen("input.txt", "r");

    if (!fp) {
        fprintf(stderr, "cannot open the file\n");
        exit(EXIT_FAILURE);
    }

    fscanf(fp, "%d%d", &EXIT_ROW, &EXIT_COL);

    for (int k = 0; k <= EXIT_COL + 1; k++) {
         maze[0][k] = 1;
         maze[EXIT_ROW+1][k] = 1;
    }
    for (int k = 0; k <= EXIT_ROW + 1; k++) {
         maze[k][0] = 1;
         maze[k][EXIT_COL+1] = 1;
    }
    for (int i = 1; i <= EXIT_ROW; i++) {
        for (int j = 1; j <= EXIT_COL; j++) 
            fscanf(fp, "%d", &maze[i][j]);
    }

    /* maze 입력 확인 
    for (int i = 0; i <= EXIT_ROW + 1; i++) {
        for (int j = 0; j <= EXIT_COL + 1; j++) 
            printf("%d ", maze[i][j]);
        printf("\n");
    }*/
    path();


}

void push(element item)
{ /* add an item to the global stack */
    if (top >= MAX_STACK_SIZE-1)
        stackFull(); /* final state */
    stack[++top] = item;
}

element pop()
{ /* delete and return the top element from the stack */
    if (top == -1)
        return stackEmpty(); /* returns an error key */
    return stack[top--];
}

element stackEmpty() {
    fprintf(stderr, "stack is empty, cannot delete element\n");
    exit(EXIT_FAILURE);
}

void stackFull() {
    fprintf(stderr, "stack is full, cannot add element\n");
    // fprintf(stderr, "current stack elements : \n");

    /*
    while (top > -1) {
        element item = pop();
        printf("%d %s\n", item.id, item.name);
    }*/

    exit(EXIT_FAILURE);
}

void path() {
    int i, row, col, nextRow, nextCol, dir, found = FALSE;
    element position;
    mark[1][1] = 1; top = 0;
    stack[0].row = 1; stack[0].col = 1; stack[0].dir = 1;
    
    while (top > -1 && !found) {
        position = pop();
        row = position.row; 
        col = position.col; 
        dir = position.dir;

        while (dir < 8 && !found) {
            nextRow = row + move[dir].vert;
            nextCol = col + move[dir].horiz;
            if (nextRow == EXIT_ROW && nextCol == EXIT_COL)
                /* 탈출 */
                found = TRUE;
            else if (!maze[nextRow][nextCol] &&
                     !mark[nextRow][nextCol]) {
                mark[nextRow][nextCol] = 1;

                position.row = row; position.col = col;
                position.dir = ++dir;
                push(position);

                row = nextRow; 
                col = nextCol; 
                dir = 0;
            } else ++dir;
        }
    }
    if (found) {
        printf("The path is :\n");
        printf("row col\n");
        
        for (i = 0; i <= top; i++) {
            printf("%2d%5d\n", stack[i].row, stack[i].col);
        }

        printf("%2d%5d\n", row, col);
        printf("%2d%5d\n", EXIT_ROW, EXIT_COL);
    } else 
        printf("The maze does not have a path\n");
}
