/* cpadd */

#include <stdio.h>
#include <stdlib.h>

#define COMPARE(a,b) (((a)>(b))?1:(((a)==(b))?0:-1))
#define TRUE 1
#define FALSE 0

#define MALLOC(p, s) {\
    (p) = malloc((s));\
    if (!(p)) {\
        fprintf(stderr, "malloc failed;");\
        exit(EXIT_FAILURE);\
    }\
}

/* 다항식 노드 구조체 */
typedef struct polyNode *polyPointer;
typedef struct polyNode {
    int coef;
    int expon;
    polyPointer link;
} polyNode;

/* 함수 원형 선언 */
polyPointer getNode(void);
void attach(int coefficient, int exponent, polyPointer *ptr);
polyPointer cpadd(polyPointer a, polyPointer b);
void printCircularPoly(polyPointer first);

int main() {
    /* 1. 테스트용 원형 다항식 a 생성: 3x^14 + 2x^8 + 1 */
    polyPointer a = getNode();
    a->expon = -1; /* a의 헤더 노드 지수는 -1 */
    polyPointer lastA = a;
    attach(3, 14, &lastA);
    attach(2, 8, &lastA);
    attach(1, 0, &lastA);
    lastA->link = a; /* 마지막 노드가 다시 헤더를 가리키게 하여 원형으로 만듦 */

    /* 2. 테스트용 원형 다항식 b 생성: 8x^14 - 3x^10 + 10x^6 */
    polyPointer b = getNode();
    b->expon = -1; /* b의 헤더 노드 지수는 -1 */
    polyPointer lastB = b;
    attach(8, 14, &lastB);
    attach(-3, 10, &lastB);
    attach(10, 6, &lastB);
    lastB->link = b; /* 원형으로 닫기 */

    /* 출력 테스트 */
    printf("Polynomial a : ");
    printCircularPoly(a);
    printf("Polynomial b : ");
    printCircularPoly(b);

    /* 3. 다항식 덧셈 수행 (이미지의 cpadd 호출) */
    polyPointer c = cpadd(a, b);

    printf("Result c(a+b): ");
    printCircularPoly(c);

    return 0;
}

/* 새로운 노드를 동적 할당하여 반환하는 함수 (이미지의 getNode 구현) */
polyPointer getNode(void) {
    polyPointer temp;
    MALLOC(temp, sizeof(*temp));
    return temp;
}

/* 새로운 항을 결과 다항식에 붙이는 함수 */
void attach(int coefficient, int exponent, polyPointer *ptr) {
    polyPointer temp = getNode();
    temp->coef = coefficient;
    temp->expon = exponent;
    /* cpadd 함수 마지막에 lastC->link = c 로 한 번에 닫아주므로, 
       여기서는 link를 신경쓰지 않고 그냥 뒤에 이어 붙이기만 합니다. */
    (*ptr)->link = temp;
    *ptr = temp; /* ptr이 항상 맨 마지막 노드를 가리키도록 갱신 */
}

/* 🎯 [이미지의 핵심 코드] 원형 연결 리스트 덧셈 함수 */
polyPointer cpadd(polyPointer a, polyPointer b) {
    /* polynomials a and b are singly linked circular lists with a header node.
       Return a polynomial which is the sum of a and b */
    polyPointer startA, c, lastC;
    int sum, done = FALSE;
    
    startA = a;            /* a가 한 바퀴를 다 돌았는지 확인하기 위해 시작점 기록 */
    a = a->link;           /* a와 b의 헤더 노드를 건너뛰고 첫 번째 실제 항으로 이동 */
    b = b->link; 
    
    c = getNode();         /* sum을 위한 새로운 헤더 노드 c 생성 */
    c->expon = -1;         /* 헤더 노드의 지수는 항상 -1 */
    lastC = c;
    
    do {
        switch (COMPARE(a->expon, b->expon)) {
            case -1: /* a->expon < b->expon */
                attach(b->coef, b->expon, &lastC);
                b = b->link;
                break;
                
            case 0: /* a->expon == b->expon */
                if (startA == a) { 
                    /* 헤더 노드(-1)끼리 만났고, a가 원점을 돌아왔다면 종료! */
                    done = TRUE; 
                }
                else {
                    sum = a->coef + b->coef;
                    if (sum) attach(sum, a->expon, &lastC);
                    a = a->link; 
                    b = b->link;
                }
                break;
                
            case 1: /* a->expon > b->expon */
                attach(a->coef, a->expon, &lastC);
                a = a->link;
                break;
        }
    } while (!done);
    
    lastC->link = c; /* 마지막 노드가 다시 헤더 노드 c를 가리키게 하여 원형 리스트 완성 */
    return c;
}

/* 원형 다항식 출력 함수 */
void printCircularPoly(polyPointer head) {
    /* 헤더 노드를 건너뛰고 첫 번째 실제 데이터부터 시작 */
    polyPointer curr = head->link;
    
    /* 다시 헤더 노드(head)를 만나기 전까지 빙글 돌면서 출력 */
    while (curr != head) {
        if (curr->coef >= 0 && curr != head->link) printf("+");
        
        if (curr->expon == 0) printf("%d ", curr->coef);
        else printf("%dx^%d ", curr->coef, curr->expon);
        
        curr = curr->link;
    }
    printf("\n");
}
