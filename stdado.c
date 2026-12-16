#include <stdio.h>

typedef struct student{
    char name[50];
    int age;
    int sex;
    int score;
}student;

int main(void){
    struct student std1;

    //名前入力//
    printf("生徒の名前を入力してください:");
    scanf("%49s", std1.name);
    //年齢入力//
    printf("年齢を入力してください:");
    scanf("%d", &std1.age);
    //性別入力//
    printf("性別を入力してください（男:1,女:2）:");
    scanf("%d", &std1.sex);
    //点数入力//
    printf("点数を入力してください:");
    scanf("%d", &std1.score);

    //出力//
    printf("-----生徒情報----\n");
    printf("名前:%s\n", std1.name);
    printf("年齢:%d歳\n", std1.age);
    if(std1.sex == 1){
        printf("性別:男\n");
    }else if(std1.sex == 2){
        printf("性別:女\n");
    }else{
        printf("性別:不明\n");
    }
    printf("点数:%d\n", std1.score);

    return 0;
}