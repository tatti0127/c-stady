#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct student{
    char name[50];
    int age;
    int sex;
    int score;
}student;

void stdadd(struct student a[], int std){
    printf("名前:");
    scanf("%49s", a[std].name);
    printf("年齢:");
    scanf("%d", &a[std].age);
    printf("性別(男:1,女:2,その他:3):");
    scanf("%d", &a[std].sex);
    printf("点数(0~100):");
    scanf("%d", &a[std].score);
}

void stdshow(struct student a[], int std){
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

void stdcmp(struct student a[], int std){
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

void studentrenew(struct student a[], int std){
    char stdname[50];
    printf("更新する生徒の名前を入力してください：");
    scanf("%49s", stdname);
    for(int i = 0; i < std; i++){
        if(strcmp(stdname,a[i].name) == 0){
            stdadd(a,i);
            break;
        }
    }
    printf("該当する生徒が見当たりません\n");
}

void scoreave(struct student a[], int std){
    int total = 0;
    double ave;
    for(int i = 0; i < std; i++){
        total = total + a[i].score;
    }
    ave = (double)total / std;
    printf("平均値は%f点です。\n", ave);
}

void stddelete(struct student a[], int std){
    char delename[50];
    printf("削除する名前を入力してください：");
    scanf("%49s", delename);
    for(int i = 0; i < std; i++){
        if(strcmp(a[i].name, delename) == 0){
            for(int j = i; j < std; j++){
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

struct student *stdload(int *std){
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

int main(void){
    int manu = 0;
    int std = 0;
    struct student *b;
    b = stdload(&std);
    printf("%d人読み込みました。\n", std);
    while(manu != 8){
        printf("----メニュー選択----\n");
        printf("1.生徒登録\n");
        printf("現在の登録生徒数：%d人\n", std);
        printf("2.登録生徒一覧\n");
        printf("3.名前検索\n");
        printf("4.平均点算出\n");
        printf("5.削除\n");
        printf("6.更新\n");
        printf("7.保存\n");
        printf("8.終了\n");
        printf("選択:");
        scanf("%d", &manu);
        if(manu == 1){
            b = realloc(b, sizeof(struct student) * (std + 1));
            if(b == NULL){
                printf("メモリ確保失敗\n");
                return 1;
            }
            stdadd(b,std);
            std++;
        }else if(manu == 2){
            for(int i = 0; i < std; i++){
                stdshow(b,i);
            }
        }else if(manu == 3){
            stdcmp(b,std);
        }else if(manu == 4){
            scoreave(b,std);
        }else if(manu == 5){
            stddelete(b,std);
            std--;
        }else if(manu == 6){
            studentrenew(b,std);
        }else if(manu == 7){
            stdsave(b,std);
        }else if(manu == 8){
            printf("生徒メニューを終了します。\n");
            free(b);
        }else{
            printf("1~8で入力してください\n");
        }
    }
    return 0;
}