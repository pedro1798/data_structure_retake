/*
 * 2022117156 박상준 
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
   int ary[3] = {8, 2, 8};
   int *p = ary;

   printf("ary를 이용한 출력\n");

   for (int i = 0; i < 3; i++) 
       printf("%d ", ary[i]);
   
   printf("\np를 이용한 출력\n");
   
   for (int i = 0; i < 3; i++) 
       printf("%d ", *(p+i));

   return 0;
}

