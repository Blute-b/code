/*
问题描述： 
对于 n 个元素的关键字序列{K1，K2，…，Kn}，当且仅当满足下列关系时称其为堆，其中
2i 和2i+1 应不大于n。 

现给出n个关键子构成的序列，请编程判断其是否为堆。 
输入说明： 
输入为两行，第一行为一个正整数n（2≤n≤100），表示关键字序列的长度。第二行为n个整数，
表示关键字序列的元素。 
输出说明： 
如果输入的整数序列是小顶堆，则输出“Min heap”，若是大顶堆，则输出“Max heap”，否则输
出“Not heap”，换行。 
测试样例： 
输入样例1 
6 
12 36 24 85 47 30 
输出样例1 
Min heap 
输入样例2 
7 
91 36 53 12 30 85 24 
输出样例2 
Not heap
*/

#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;

    int k[105];
    for(int i = 1 ; i <= n ; i++){
        cin >> k[i];
    }

    bool isMax = true;
    bool isMin = true;

    for(int i = 1 ; i <= n / 2 ; i++){
        if(k[i] > k[2 * i]) isMin = false;
        if(k[i] < k[2 * i]) isMax = false;

        if(2 * i + 1 <= n){
            if(k[i] > k[2 * i + 1]) isMin = false;
            if(k[i] < k[2 * i + 1]) isMax = false;
        }
    }

    if(isMin){
        cout << "Min heap" << endl;
    }else if(isMax){
        cout << "Max heap" << endl;
    }else{
        cout << "Not heap" << endl;
    }

    return 0;
}