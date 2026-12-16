#include <stdio.h>

typedef struct student{
    char name[50];
    int age;
    int sex;
    int score;
}student;

void memberadd(struct student b[], int c){
    printf("----%d人目----\n", c);
    printf("名前を入力してください：");
    scanf("%49s", b[c].name);
    printf("年齢を入力してください：");
    scanf("%d", &b[c].age);
    printf("性別を入力してください：");
    scanf("%d", &b[c].sex);
    printf("点数を入力してください：");
    scanf("%d", &b[c].score);
}

void showstudent(struct student b[], int c){
    printf("----%d人目----", c);
    printf("名前:%s\n", b[c].name);
    printf("年齢:%d\n", b[c].age);
    if(b[c].sex == 1){
        printf("性別:男\n");
    }else if(b[c].sex == 2){
        printf("性別:女\n");
    }else{
        printf("性別:不明\n");
    }
    printf("点数:%d\n", b[c].score);
}

int main(void){
    int x;
    struct student a[51];
    printf("登録する生徒数を入力してください(1~50):\n");
    scanf("%d", &x);
    //入力フェーズ//
    for(int i = 1; i <= x; i++){
        memberadd(a,i);
    }
    //出力フェーズ
    for(int i = 1; i <= x; i++){
        showstudent(a,i);
    }
    return 0;
}