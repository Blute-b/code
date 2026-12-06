/*
描述：
如果一个字符串可以由某个长度为k的字符串重复多次得到，我们说该串以k为周期。
例如，abcabcabcabc以3为周期（注意，它也以6和12为周期）。
输入一个长度不超过80的串，输出它的最小周期。
输入说明：
每组数据为一个字符串。
输出说明：
输出每组字符串的最小周期。
输入样例：
GeeGeeGee
输出样例：
3
*/

#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s;

    cin >> s;

    int n = s.size();

    for(int k = 1 ; k <= n ; k++){
        if(n % k != 0){
            continue;
        }

        int i = k;
        while(i < n && s[i] == s[i - k]){
            i++;
        }

        if(i == n){
            cout << k << '\n';
            break;
        }
    }

    return 0;
}