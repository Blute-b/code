/*
问题描述：
	用除留余数法和线性探测再散列的冲突解决方法构造哈希表
输入：
	输入数据第一行为两个正整数分别为：哈希表表长m（m<100）和除数p
    （p<=m）。后面每一行是一个整数关键字，以-1作为输入的结束。
输出：
若输入的关键字在哈希表中已存在，则输出该关键字在哈希表中的位置，
继续等待输入下一个关键字。若输入的关键字在哈希表中不存在，
则判断当前哈希表中关键字的个数是否等于m-1，
若相等，则输出“Table full”，程序结束；
否则将关键字插入哈希表，并输出该关键字插入在哈希表中的位置，
继续等待输入下一个关键字。

示例输入：
5 3
1
2
3
4
5
-1
示例输出：
1
2
0
3
Table full

*/

#include <iostream>
using namespace std;

int main()
{
    int m,p;
    cin >> m >> p;

    int table[105];
    for(int i = 0 ; i < m ; i++){
        table[i] = -1;
    }


    int count = 0;
    int key;

    while(cin >> key && key != -1){
        int pos = key % p;

        while(table[pos] != -1 && table[pos] != key){
            pos = (pos + 1) % m;
        }

        if(table[pos] == key){
            cout << pos << endl;
        }else{
            if(count == m - 1){
                cout << "Table full" << endl;
                return 0;
            }
            table[pos] = key;
            count++;
            cout << pos << endl;
        }
    }

    return 0;
}