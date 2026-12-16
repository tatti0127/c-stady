#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int id;
    char name[32];
} Student;

int main(void){
    Student *p = malloc(sizeof(Student));

    p->id = 1;
    strcpy(p->name, "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA");

    free(p);
    return 0;
}