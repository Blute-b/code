/*
问题描述 
已知N个人（以编号1，2，3，...，N分别表示）排成一列, 第一轮从编号为1的人开始依次报数，
数到2的倍数的人出列；第二轮从头开始依次报数，数到3的倍数的人出列；
第三轮再次从头开始依次报数，数到2的倍数的人出列；
第四轮从头开始依次报数，数到3的倍数的人出列；
依此规律重复下去，直到队列中的人数不超过三个为止。
要求输出此时队列中剩下的人在初始队列中的编号。
问题输入 
一个正整数N，表示初始人数，N≤5000。
问题输出 
输出队列中剩下的人在初始队列中的编号，编号之间有一个空格。
输入样例 
20
输出样例 
1 7 19
提示
可以使用队列，每次操作时对队列中元素进行判断，不需要舍弃的就重新加入队列；
*/

#include <iostream>
#include <queue>

using namespace std;

int main()
{
    int n;
    cin >> n;

    queue<int> q;

    for(int i = 1 ; i <= n ; i++){
        q.push(i);
    }

    int num = 2;

    while(q.size() > 3){
        int count = q.size();

        for(int i = 1 ; i <= count ; i++){
            int person = q.front();
            q.pop();

            if(i % num != 0){
                q.push(person);
            }
        }

        if(num == 2){
            num = 3;
        }else if(num == 3){
            num = 2;
        }
    }

    while(!q.empty()){
        cout << q.front();
        q.pop();

        if(!q.empty()){
            cout << " ";
        }
    }

    cout << endl;
}