/*
题目： 找位置
问题描述
    对给定的一个字符串，找出有重复的字符，并给出其位置。
输入格式
    输入包括一个由字母和数字组成的字符串，其长度不超过 100。
输出格式
    可能有多组测试数据，对于每组数据，
    按照样例输出的格式将字符出现的位置标出。
    1、下标从 0 开始。
    2、相同的字母在一行表示出其出现过的位置。
样例输入
    abcaaAB12ab12
样例输出
    a:0,a:3,a:4,a:9
    b:1,b:10
    1:7,1:11
    2:8,2:12
样例说明
    给定字符串中重复的字母有 a,b,1,2，依次输出上述每个字母在字符串中的全部位置。
*/


#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s;
    while(cin >> s){
        int n = s.size();
        bool visited[105] = {false};

        for(int i = 0 ; i < n ; i++){
            if(visited[i]) continue;

            int pos[105];
            int count = 0;

            for(int j = i ; j < n ; j++){
                if(s[i] == s[j]){
                    visited[j] = true;
                    pos[count++] = j;
                }
            }

            if(count >= 2){
                for(int k = 0 ; k < count ; k++){
                    if(k > 0) cout << ",";
                    cout << s[i] << ":" << pos[k];
                }
                cout << endl;
            }
        }
    }

    return 0;
}