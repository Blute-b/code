/*
题目描述
串的匹配问题。给定两个字符串S=“s1s2…sn”? 和T=“t1t2…tm”，
在主串S（又称为目标串）中查找模式串T的过程称为串匹配，也叫做模式匹配。
如果T是S的子串，返回T在S中首次出现的位置（默认字符串第一个字符的下标为1），如若不是则返回0。
输入格式:
输入为两行，第一行为主串S，第二行为模式串T。
输出格式:
输出T在S中首次出现的位置。如果T不是S的子串，则输出0.

输入样例:
ABABABC
ABA

输出样例：
1

*/

#include <iostream>
#include <cstring>

#define MAXLEN 1000

using namespace std;

void get_next(const char T[],int m,int next[]){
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

int KMP(const char S[],int n,const char T[],int m,const int next[]){
    int i = 1;
    int j = 1;

    while(i <= n && j <= m){
        if(j == 0 || S[i] == T[j]){
            ++i;
            ++j;
        }else{
            j = next[j];
        }
    }

    if(j > m){
        return i - m;
    }else{
        return 0;
    }

}

int main()
{
    char S[MAXLEN + 2];
    char T[MAXLEN + 2];

    cin >> (S + 1) >> (T + 1);

    int n = strlen(S + 1);
    int m = strlen(T + 1);

    if(m == 0){
        cout << 0 << endl;
        return 0;
    }

    int next[MAXLEN + 2];
    get_next(T,m,next);

    int pos = KMP(S,n,T,m,next);

    cout << pos << endl;
    return 0;
}