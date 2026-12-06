#include <iostream>
#include <string.h>

#define MAXLEN 1000

void get_next(const char T[], int m, int next[]){
    int i = 1;
    int j = 0;

    next[1] = 0;

    while(i < m){
        if(j == 0 || T[i] == T[j]){
            ++i;
            ++j;
            next[i] = j;
        }else{
            j = next[j];
        }
    }
}

void get_nextval(const char T[], int m , int nextval[]){
    int i = 1;
    int j = 0;

    nextval[1] = 0;

    while(i < m){
        if(j == 0 || T[i] == T[j]){
            ++i;
            ++j;

            if(T[i] != T[j]){
                nextval[i] = j;
            }else{
                nextval[i] = nextval[j];
            }
        }else{
            j = nextval[j];
        }
    }
}

//jump是next或者nextval数组
int KMP(const char S[] , int n, const char T[] , int m , const int jump[]){
    int i = 1;
    int j = 1;

    while(i <= n && j <= m){

        if(j == 0 || S[i] == T[j]){
            ++i;
            ++j;
        }else{
            j = jump[j];
        }
    }

    if(j > m){
        return i - m;
    }

    return 0;
}

int main(void)
{
    char S[MAXLEN + 2] = {0};
    char T[MAXLEN + 2] = {0};

    int next[MAXLEN + 2];
    int nextval[MAXLEN + 2];

    int n, m;
    int pos1, pos2;
    int i;

    /* 从下标 1 开始存放字符串，下标 0 不存字符 */
    printf("请输入目标串（不含空格，最多1000个字符）：\n");
    if (scanf("%1000s", S + 1) != 1)
        return 1;

    printf("请输入模式串（不含空格，最多1000个字符）：\n");
    if (scanf("%1000s", T + 1) != 1)
        return 1;

    n = (int)strlen(S + 1);
    m = (int)strlen(T + 1);

    get_next(T, m, next);
    get_nextval(T, m, nextval);

    printf("\n下标：   ");
    for (i = 1; i <= m; ++i)
        printf("%4d", i);

    printf("\n模式串： ");
    for (i = 1; i <= m; ++i)
        printf("%4c", T[i]);

    printf("\nnext：   ");
    for (i = 1; i <= m; ++i)
        printf("%4d", next[i]);

    printf("\nnextval：");
    for (i = 1; i <= m; ++i)
        printf("%4d", nextval[i]);

    printf("\n");

    /* 同一个 KMP 函数，传入不同的跳转数组 */
    pos1 = KMP(S, n, T, m, next);
    pos2 = KMP(S, n, T, m, nextval);

    printf("\n使用 next 的匹配结果：%d\n", pos1);
    printf("使用 nextval 的匹配结果：%d\n", pos2);

    if (pos1 != 0)
        printf("模式串第一次出现在目标串的第 %d 个字符处。\n", pos1);
    else
        printf("目标串中不存在该模式串。\n");

    return 0;
}