/*
 * 2022117156 박상준
 * 본인은 이 소스파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

/*
 * key를 통한 insertion sort 로 students 구조체 정렬 
 */

#include <stdio.h>
#include <stdlib.h>
#define MAX_NAME_LEN 100
#define MAX_STUDENTS 100

typedef struct student{
    int key;
    char name[MAX_NAME_LEN];
    int grade;
} student;
student students[MAX_STUDENTS];

FILE *out;

/*
 * [...| (i--) | a[i] | e = a[i+1] | ...]
 */
void insert(student e, student a[], int i) {
    /* 넘겨받은 값 e(=a[j].key)가 
     * 그 직전값 a[i](=a[j-1].key)보다 작으면 
     * e자리에 (e보다 큰) 직전(인덱스가 1 작은)값을 할당하고 i를 1 줄임 
     */
    while (i >= 0 && e.key < a[i].key) {
        a[i+1] = a[i];
        i--; 
    }
    /* i-- 를 (+1로)되돌린 자리에 e 할당 */
    a[i+1] = e;
}

/* a[0:n-1] */
void insertionSort(student a[], int n) {
    int j; 
    for (j = 1; j < n; j++) {
        student temp = a[j];
        insert(temp, a, j-1);
    }
}

void printArray(student *students, int n) {
    for (int i = 0; i < n; i++) {
        printf("< %d, %s, %d >\n", 
               students[i].key,
               students[i].name,
               students[i].grade);
    }
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        fprintf(stderr, "cannot open input.txt.\n");
        exit(EXIT_FAILURE);
    }
    out = fopen("output.txt", "w");
    if (!out) {
        fprintf(stderr, "cannot open output.txt.\n");
        exit(EXIT_FAILURE);
    }

    int n;
    if (fscanf(fp, "%d", &n) != 1) {
        fprintf(stderr, "failed to read the number of students.\n");
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%d %s %d", 
                   &students[i].key, 
                   students[i].name, 
                   &students[i].grade) == EOF) {
            break;
        }
    }

    printf("<<<<<<<<<<< Input List >>>>>>>>>>\n");
    printArray(students, n);

    insertionSort(students, n);

    printf("\n<<<<<<<<<<< Sorted List >>>>>>>>>>\n");
    printArray(students, n);

    for (int i = 0; i < n; i++) {
    fprintf(out, "< %d, %s, %d >\n", 
           students[i].key,
           students[i].name,
           students[i].grade);
    }

    fclose(fp);
    return 0;
}
