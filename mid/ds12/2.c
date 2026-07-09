/*
 * 2022117156 박상준 
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */
#include <stdio.h>
#include <stdlib.h>

#define COMPARE(a,b) (((a)>(b))?1:(((a)==(b))?0:-1))
#define MALLOC(p, s) {\
    (p) = malloc((s));\
    if (!(p)) {\
        fprintf(stderr, "malloc failed;");\
        exit(EXIT_FAILURE);\
    }\
}

typedef struct polyNode *polyPointer;
typedef struct polyNode {
    int coef;
    int expon;
    polyPointer link;
} polyNode;
polyPointer a = NULL, b = NULL, c = NULL;

void inputPoly(char*, polyPointer*);
/* void findLast(polyPointer, polyPointer *); */
void insert(polyPointer*, int, int);
void printList(polyPointer);
polyPointer padd(polyPointer, polyPointer);
void attach(int, int, polyPointer*); /* 있음 */
void erase(polyPointer *); /* 교재에 있음 */

int main() {
    inputPoly("a.txt", &a);
    inputPoly("b.txt", &b);

    printf("    a :    ");
    printList(a);
    printf("    b :    ");
    printList(b);

    c = padd(a,b);

    printf("a+b=c :    ");
    printList(c);

    erase(&a);
    erase(&b);
    erase(&c);
}

void inputPoly(char *filename, polyPointer *p) {
    char flag; int coef, expon;
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "cannot open %s\n", filename);
        exit(EXIT_FAILURE);
    }
    fscanf(fp, "%c", &flag);
    
    polyPointer dummy, last;
    MALLOC(dummy, sizeof(*dummy));

    dummy->coef = 0;
    dummy->expon = -1; 
    dummy->link = NULL;

    last = dummy;
    
    while (fscanf(fp, "%d%d", &coef, &expon) != EOF) {
        if (flag == 'd') attach(coef, expon, &last); 
        else insert(&dummy, coef, expon); /*맨앞에 insert*/
    }

    *p = dummy->link;
    /* insert가 끝나고 dummy free */
    free(dummy);
    fclose(fp);
}
/*
void findLast(polyPointer first, polyPointer *last) {
    if (!first) {
        *last = NULL;
        return;
    }
    while (first->link) {
        first = first->link;
    }
    *last = first;
}
*/

void insert(polyPointer* ptr, int coef, int expon) {
    polyPointer temp;
    MALLOC(temp, sizeof(*temp));
    temp->coef = coef; temp->expon = expon;
    /* inputPoly에서만 호출되어 dummy는 항상 존재함 */
    temp->link = (*ptr)->link;
    (*ptr)->link = temp;
}

void printList(polyPointer first) {
    /* exponent 지수 coefficient 계수 */
    for (; first; first = first->link) {
        if (first->coef >= 0) {
            if (!first->expon) printf("+%d ", first->coef);
            else printf("+%dx^%d ", first->coef, first->expon);
        } else {
            if (!first->expon) printf("%d ", first->coef);
            else printf("%dx^%d ", first->coef, first->expon);
        }
    }
    printf("\n");
}

polyPointer padd(polyPointer a, polyPointer b) {
    /* temp 는 dummy와 같은 동작을 한다 */
    polyPointer c, rear, temp;
    int sum;
    MALLOC(rear, sizeof(*rear));
    rear->coef = 0; rear->expon = -1; rear->link = NULL;
    c = rear;

    while (a && b) {
        /* 지수 exponent를 비교, a, b 둘 중 하나라도 항을 전부 소비하면 탈출 */
        switch (COMPARE(a->expon, b->expon)) {
            case -1: /* a < b*/
                attach(b->coef, b->expon, &rear);
                b = b->link;
                break;
            case 0: /* a == b */
                sum = a->coef + b->coef;
                /* 계수 합이 0이 아니라면 c에 attach */
                if (sum) attach(sum, a->expon, &rear);
                a = a->link; b = b->link; break;
            case 1: /* a > b */
                attach(a->coef, a->expon, &rear);
                a = a->link;
        }
    }
    for (;a;a=a->link) attach(a->coef,a->expon,&rear);
    for (;b;b=b->link) attach(b->coef,b->expon,&rear);
    rear->link = NULL;
    /* dummy 해제와 동일한 이유 */
    temp = c; c = c->link; free(temp);

    return c;
}

void attach(int coefficient, int exponent, polyPointer *last) {
    polyPointer temp;
    MALLOC(temp, sizeof(*temp));
    temp->coef = coefficient;
    temp->expon = exponent;
    temp->link = NULL;
    (*last)->link = temp; /* 기존 last가 가리키던 노드에 temp를 붙임 */
    *last = temp; /* last 포인터가 새로 붙인 temp 노드를 가리키도록 업데이트 */
}

void erase(polyPointer *ptr) {
    polyPointer temp;
    while (*ptr) {
        temp = *ptr;
        *ptr = (*ptr)->link;
        free(temp);
    }
}
