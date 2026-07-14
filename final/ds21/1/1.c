/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다. 
 */

/*
 * max heap sort 
 */
#include <stdio.h>
#include <stdlib.h>
#define MAX_STACK_SIZE 100
#define SWAP(a, b, t) {\
    (t) = (a); (a) = (b); (b) = (t);\
}

typedef struct element {
    int key;
} element;
element  a[MAX_STACK_SIZE];
FILE *out;

void printArr(int n) {
    for (int i = 1; i <= n; i++)
        printf("%d ", a[i].key);
}

void adjust(element a[], int root, int n) {
    /* 
     * adjust 함수(일반적으로 heapify라고도 부름)가 정상적으로 동작하기 위해서는 
     * 아주 중요한 대전제가 있습니다. 바로 "내가 조정하려는 노드의 왼쪽 
     * 서브 트리와 오른쪽 서브 트리가 이미 Max Heap 구조를 만족하고 
     * 있어야 한다"는 것입니다.
     */
    int child, rootkey;
    element temp;
    temp = a[root];
    rootkey = a[root].key;
    child = 2 * root;
    while (child <= n) {
        if ((child < n) &&
            (a[child].key < a[child+1].key))
            child++;
        if (rootkey > a[child].key)
            break;
        else {
            a[child / 2] = a[child];
            child *= 2;
        }
    }
    a[child/2] = temp;
}

/* a[1:n] */
void heapSort(element a[], int n) {
    /* 정렬 안 된 CBT 리스트를 max heap으로 정렬 */
    printf("<<<<<<<<<< executing heap sort  >>>>>>>>>>\n");

    int i, j;
    element temp;

    /*
     * 완전 이진 트리(Complete Binary Tree)를 1번 인덱스부터 시작하는 배열로 
     * 매핑해보면, 흥미로운 수학적 성질이 있습니다. 인덱스 (n/2) + 1부터 n까지 
     * 절반에 해당하는 노드들은 전부 자식이 없는 리프 노드(Leaf Node)가 됩니다.
     * 리프 노드는 밑으로 비교해서 자리를 바꿀 자식이 아예 없습니다.
     * 즉, 자식이 없으므로 그 노드 하나만 떼어놓고 보면 그 자체로 이미 
     * 완벽한(크기가 1인) Max Heap 상태입니다.
     * 굳이 adjust 연산을 해줄 필요가 없기 때문에, 자식을 가지고 있는 노드 중 
     * 가장 마지막 번호인 n/2번 노드부터 연산을 시작하는 것입니다.
     */

    for (i = n/2; i > 0; i--) {
        adjust(a, i, n);
    }

    printf("after initialization of max heap...\n");
    printArr(n); printf("\n\n");

    int k = 1;

    for (i = n-1; i > 0; i--) {
        /* 가장 큰 값을 배열 맨 뒤(a[n] 부터 왼쪽으로 채워짐)로 고정 */
        SWAP(a[1], a[i+1], temp);
        adjust(a, 1, i);

        printf("step %2d: ", k++);
        printArr(n); printf("\n");

    }
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt");
        exit(EXIT_FAILURE);
    }
    out  = fopen("output.txt", "w");
    if (!out) {
        fprintf(stderr, "cannot open input.txt");
        exit(EXIT_FAILURE);
    }

    int n; fscanf(fp, "%d", &n);

    /* 일단 입력을 CBT로 받음 */
    for (int i = 1; i <= n; i++) 
        fscanf(fp, "%d", &a[i].key);

    printf("<<<<<<<<<< Input List >>>>>>>>>>\n");
    printArr(n); printf("\n\n");
    

    heapSort(a, n);

    printf("\n<<<<<<<<<< Sorted List >>>>>>>>>>>>\n");
    printArr(n); printf("\n\n");
    for (int i = 1; i <=n; i++) {
        fprintf(out, "%d " , a[i].key);
    }
    
    fclose(fp);
    fclose(out);

    return 0;
}
