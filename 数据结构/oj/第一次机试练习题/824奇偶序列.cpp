/*
问题描述 
输入一个整数组成的序列，然后将序列中的奇数位置结点依序放在前面，
偶数位置结点依序放在后面，组成一个新的序列。输出此新序列。
问题输入
输入共两行，第一行是一个正整数n，表示序列长度，n<100。
第二行是n个整数，中间用空格隔开，表示序列中的元素。
问题输出
在一行上输出新生成的序列，数字中间用空格隔开。
输入样例
7
10 2 30 4 50 60 7
输出样例
10 30 50 7 2 4 60
*/

#include <iostream>
#include <stack>
using namespace std;

int main()
{
    int n;
    cin >> n;

    int a[n];
    for(int i = 0 ; i < n ; i++){
        cin >> a[i];
    }

    stack<int> odd;
    stack<int> even;

    for(int i = n - 1 ; i >= 0 ; i--){
        if(i % 2 == 0){
            odd.push(a[i]);
        }else{
            even.push(a[i]);
        }
    }

    bool first = true;

    while(!odd.empty()){
        if(!first){
            cout << " ";
        }

        cout << odd.top();
        odd.pop();
        first  = false;
    }

    while(!even.empty()){
        cout << " " << even.top();
        even.pop();
    }

    return 0;
}