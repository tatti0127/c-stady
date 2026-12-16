#ifndef STUDENT_H
#define STUDENT_H

typedef struct student{
    char name[50];
    int age;
    int sex;
    int score;
}student;

void stdadd(struct student a[], int std);
void stdshow(struct student a[], int std);
void stdcmp(struct student a[], int std);
void studentrenew(struct student a[], int std);
void scoreave(struct student a[], int std);
void stddelete(struct student a[], int std);


#endif