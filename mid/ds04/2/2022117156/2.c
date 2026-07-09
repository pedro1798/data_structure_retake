/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <time.h>
#include "selectionSort.h"
#define MAX_SIZE 2001

int main(void) {
    int i, n, step = 10;
    int a[MAX_SIZE];
    double duration;

    FILE *fp = fopen("out.txt", "w");

    fprintf(fp, "   n     repetitions       time\n");
    
    for(n = 0; n < 2001; n += step) {
        long repetitions = 0;
        clock_t start = clock();

        do {
            repetitions++;

            for(i = 0; i < n; i++)
                a[i] = n - 1;

            sort(a, n);
        } while (clock() - start < 1000); 

        duration = ((double)(clock() - start) 
            / CLOCKS_PER_SEC);
        
        duration /= repetitions;

        fprintf(fp, "%6d   %9ld    %f\n", n, repetitions
                ,duration);
        
        if (n == 100) step = 100;
    }

    fclose(fp);
}
