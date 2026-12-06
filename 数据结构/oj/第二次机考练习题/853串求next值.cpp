/*
问题描述：
	所设计的程序能够通过编译。
    并能够实现从输入一个长度为n的顺序串str，并求出顺序串str的next值。
输入格式:
	首先输入串的长度n，然后输入顺序串str.
输出格式:
	输出str的next值，以空格分隔。
样例输入:
	8
	a b c a b c b c
样例输出:
	-1 0 0 0 1 2 3 0
*/

#include <iostream>
using namespace std;

void get_next(const char str[], int n, int next[]){
    int i = 0;
    int j = -1;

    next[0] = -1;

    while(i < n - 1){
        if(j == -1 || str[i] == str[j]){
            i++;
            j++;
            next[i] = j;
        }else{
            j = next[j];
        }
    }
}

int main()
{
    int n;
    int next[10000];
    char str[10000];
    cin >> n;

    for(int i = 0 ; i < n ; i++){
        cin >> str[i];
    }
    
    get_next(str,n,next);
    
    cout << next[0];
    for(int i = 1 ; i < n ; i++){
        cout << " " << next[i];
    }
    cout << '\n';

    return 0;
}