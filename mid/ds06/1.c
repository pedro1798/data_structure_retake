/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define COMPARE(a, b) (((a) > (b)) - ((a) < (b))) 
#define MAX_TERMS 100

void inputPoly(char *fname, int *startA, int *finishA, int *startB, int *finishB);
void printPoly( int start, int finish );
void attach(float, int);
void padd(int, int, int, int, int*, int*);

typedef struct {
    float coef;
    int exp;
}term;

term terms[MAX_TERMS];
int avail = 0;

int main() {
    int startA, startB, startD, 
        finishA, finishB, finishD;

    inputPoly("input.txt", &startA,  &finishA, 
                                  &startB,  &finishB);

    printf("two input polynomials...\n");

    printf("A(x) = ");
    printPoly(startA ,finishA);

    printf("B(x) = ");
    printPoly(startB ,finishB);

    padd(startA, finishA, startB, finishB, &startD, &finishD);

    printf("\nthe result of polynomial addition...\n");
    printf("D(x) = A(x) + B(x) = \n");
    printPoly(startD ,finishD);

    return 0;
}

void attach(float coefficient, int exponent) {
    if (avail >= MAX_TERMS) {
        fprintf(stderr, "Too many terms in the polynomial\n");
        exit(EXIT_FAILURE);
    }
    terms[avail].coef = coefficient;
    terms[avail++].exp = exponent;
}

void padd(int startA, int finishA, int startB,
          int finishB, int *startD, int *finishD) {
    float coefficient;
    *startD = avail;
    
    while (startA <= finishA && startB <= finishB) {
        switch (COMPARE(terms[startA].exp, terms[startB].exp)) {
            case -1:
                attach(terms[startB].coef, terms[startB].exp);
                startB++;
                break;
            case 0: 
                coefficient = terms[startA].coef + 
                              terms[startB].coef;
                if (coefficient)
                    attach(coefficient, terms[startA].exp);
                startA++;
                startB++;
                break;
            case 1:
                attach(terms[startA].coef, terms[startA].exp);
                startA++;
        }
    }
    for (; startA <= finishA; startA++)
        attach(terms[startA].coef, terms[startA].exp);
    for (; startB <= finishB; startB++)
        attach(terms[startB].coef, terms[startB].exp);
    *finishD = avail - 1;
}

void inputPoly(char *fname, int *startA, int *finishA, int *startB, int *finishB) {
    FILE *fp = fopen(fname, "r");
    if (fp == NULL) return;

    int a_len, b_len;
    fscanf(fp, "%d %d", &a_len, &b_len);
    
    // 인덱스임에 주의
    *startA = 0; 
    *finishA = a_len - 1;

    *startB = *finishA + 1;
    *finishB = *startB + b_len - 1;
    
    for (int i = 0; i < a_len + b_len; i++) {
        fscanf(fp, "%f %d", &terms[i].coef, &terms[i].exp);
    }

    avail = a_len + b_len;

    fclose(fp);
}

void printPoly(int start, int finish) {
    for (int i = start; i <= finish; i++) {
        // 상수항(exp == 0)이면 계수만, 아니면 x^n까지 출력
        if (terms[i].exp == 0) {
            printf("%.1f", terms[i].coef);
        } else {
            printf("%.1fx^%d", terms[i].coef, terms[i].exp);
        }

        // 마지막 항이 아니면 " + " 출력
        if (i < finish) {
            printf(" + ");
        } else {
            printf("\n");
        }
    }
}
