#include <stdio.h>

int main(void){
    int manu = 0;

    while(manu != 2){
        printf("====電卓====\n");
        printf("計算：1\n");
        printf("終了：2\n");
        printf("選択：");
        scanf("%d", &manu);
        if(manu == 2){
            printf("電卓を終了します。\n");
        }else if(manu == 1){
            double a,b;
            char c;
            printf("式を入力してください(例:1 + 2):");
            scanf("%lf %c %lf", &a, &c, &b);
            switch(c)
            {
                case '+':
                printf("結果: %.2f\n", a + b);
                break;
                case '-':
                printf("結果: %.2f\n", a - b);
                break;
                case '*':
                printf("結果: %.2f\n", a * b);
                break;
                case '/':
                if(b == 0){
                    printf("0では割り切れません");
                }else{
                    printf("結果: %.2f\n", a / b);
                }
                break;
                default:
                printf("無効な演算子です。\n");
            }
        }else{
            printf("1か2を選択してください!!!\n");
        }
    }

    return 0;
}