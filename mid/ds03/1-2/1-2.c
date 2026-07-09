/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>

float sum(float[], int);
float rsum(float[], int);

int main() {
	float arr[10];
	for (int i = 0; i < 10; i++) arr[i] = (float)i + 1.0;
	
	printf("sum: 1에서 10까지의 합은 %f\n", sum(arr, 10));
	printf("rsum: 1에서 10까지의 합은 %f\n", rsum(arr, 10));

	return 0;
}

float sum(float list[], int n) {
	float tempsum = 0;
	int i;
	for (i = 0; i < n; i++)
		tempsum += list[i];
	return tempsum;
} 

float rsum(float list[], int n) {
	if (n) 
		return rsum(list, n - 1) + list[n - 1];
	return 0;
}
