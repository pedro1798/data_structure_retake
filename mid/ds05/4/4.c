/*
 * 2022117156 박상준
 * 본인은 이 소스 파일을 다른 사람의 소스를 복사하지 않고 직접 작성하였습니다.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FALSE 0
#define TRUE 1

typedef struct {
    char name[20];
    int age;
    float salary;
} humanBeing;

int humansEqual(humanBeing *person1, humanBeing *person2) {
    if(strcmp(person1->name, person2->name) != 0)
        return FALSE;

    if(person1->age != person2->age )
        return FALSE;

    if(person1->salary != person2->salary )
        return FALSE;

    return TRUE;
}

int main() {
    humanBeing person1, person2; 

    printf("Input person1's name, age, salary :\n");
    fgets(person1.name, sizeof(person1.name), stdin);
    scanf("%d", &person1.age);
    scanf("%f", &person1.salary);
    
    while (getchar() != '\n');

    printf("\nInput person2's name, age, salary :\n");
    fgets(person2.name, sizeof(person2.name), stdin);
    scanf("%d", &person2.age);
    scanf("%f", &person2.salary);

    if (humansEqual(&person1, &person2) == TRUE)
        printf("\n=>The two human beings are the same\n");
    else 
        printf("\n=>The two human beings are not the same\n");

    return 0; 
}
