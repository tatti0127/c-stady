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
    int num = 0;
    int member = 1;
    struct student b[1000];
    while(num != 3){
        printf("----メニュー選択----\n");
        printf("1.学生追加\n");
        printf("2.一覧表示\n");
        printf("3.終了\n");
        printf("選択:");
        scanf("%d", &num);

        if(num == 1){
            memberadd(b,member);
            member++;
        }else if(num == 2){
            for(int i = 1; i < member; i++){
                showstudent(b,i);
            }
        }else if(num == 3){
            printf("学生情報表示を終了します。\n");
        }
    }
    return 0;
}