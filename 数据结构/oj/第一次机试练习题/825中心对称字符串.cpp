/*
描述：
对于有n个字符的字符串，设计算法判断字符串是否中心对称。例如，xyzzyx和xyzyx都是中心对称的字符串。
输入说明：
每组数据有2行：第一行为整数n，表示字符的个数，n小于100；第二行为n个字符组成的字符串。
输出说明：
判断这个字符串是否是中心对称的，是输出“YES”，不是输出“NO”。
输入样例：
12
ThanksThanks
输出样例：
NO
*/

#include <iostream>
#include <string>
using namespace std;

int main()
{
    int n;
    string s;

    cin >> n;
    cin >> s;

    bool flag = true;

    for(int i = 0 ; i < n / 2 ; i++){
        if(s[i] != s[n - 1 - i]){
            flag = false;
            break;
        }
    }

    if(flag){
        cout << "YES";
    }else{
        cout << "NO";
    }

    return 0;
}