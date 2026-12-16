#include <stdio.h>

typedef struct{
    int id;
    char name[32];
} Student;

int main(void){
    Student s = {1, "Hayashi"};
    Student *p = &s;

    return 0;
}