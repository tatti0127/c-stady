#include<stdio.h>
#include<string.h>
#include "student.h"

void stdadd(student a[], int std){
    printf("名前を入力:");
    scanf("%49s", a[std].name);
    printf("年齢:");
    scanf("%d", &a[std].age);
    printf("性別(男:1,女:2,その他:3):");
    scanf("%d", &a[std].sex);
    printf("点数(0~100):");
    scanf("%d", &a[std].score);
}

void stdshow(student a[], int std){
    printf("----%d人目----\n", std + 1);
    printf("名前：%s\n", a[std].name);
    printf("年齢：%d歳\n", a[std].age);
    if(a[std].sex == 1){
        printf("性別：男\n");
    }else if(a[std].sex == 2){
        printf("性別：女\n");
    }else if(a[std].sex == 3){
        printf("性別：その他\n");
    }else{
        printf("不明（選択肢が間違えています。）\n");
    }
    printf("点数:%d\n", a[std].score);
}

void stdcmp(student a[], int std){
    char src[50];
    printf("----名前検索----\n");
    printf("検索する名前を入力してください:");
    scanf("%49s", src);
    for(int i = 0; i < std; i++){
        if(strcmp(a[i].name, src) == 0){
            stdshow(a,i);
            break;
        }
    }
}

void studentrenew(student a[], int std){
    char stdname[50];
    printf("更新する生徒の名前を入力してください：");
    scanf("%49s", stdname);
    for(int i = 0; i < std; i++){
        if(strcmp(stdname,a[i].name) == 0){
            stdadd(a,i);
            return;
        }
    }
    printf("該当する生徒が見当たりません\n");
}

void scoreave(student a[], int std){
    int total = 0;
    double ave;

    if(std == 0){
    printf("学生がいません。\n");
    return;
    }
    
    for(int i = 0; i < std; i++){
        total = total + a[i].score;
    }
    ave = (double)total / std;
    printf("平均値は%f点です。\n", ave);
}

void stddelete(student a[], int std){
    char delename[50];
    printf("削除する名前を入力してください：");
    scanf("%49s", delename);
    for(int i = 0; i < std; i++){
        if(strcmp(a[i].name, delename) == 0){
            for(int j = i; j < std - 1; j++){
                strcpy(a[j].name, a[j + 1].name);
                a[j].age = a[j + 1].age;
                a[j].sex = a[j + 1].sex;
                a[j].score = a[j + 1].score;
            }
            printf("削除が完了しました。\n");
            break;
        }
    }
}