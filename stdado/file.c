#include<stdio.h>
#include<stdlib.h>
#include "file.h"


void stdsave(struct student a[], int std){
    FILE *fp;

    fp = fopen("student.dat", "w");

    for(int i = 0; i < std; i++){
        fprintf(fp, "名前:%s\n", a[i].name);
        fprintf(fp, "年齢:%d\n", a[i].age);
        fprintf(fp, "性別:%d\n", a[i].sex);
        fprintf(fp, "点数:%d\n", a[i].score);
    }

    fclose(fp);
}

student *stdload(int *std){
    FILE *fp = fopen("student.dat", "r");
    if(fp == NULL){
        *std = 0;
        return NULL; 
    }
    struct student *a = NULL;
    struct student temp;
    while(fscanf(fp,"名前:%49s\n年齢:%d\n性別:%d\n点数:%d\n", temp.name, &temp.age, &temp.sex, &temp.score) == 4){
        a = realloc(a, sizeof(struct student)* (*std + 1));
        a[*std] = temp;
        (*std)++;
    }
    fclose(fp);
    return a;
}