#include<stdio.h>
#include<stdlib.h>
#include "student.h"
#include "file.h"

int main(){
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