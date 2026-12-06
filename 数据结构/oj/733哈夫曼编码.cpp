/*
问题描述 
假设用于通信的电文由ｎ（4<n<30）个字符组成，
字符在电文中出现的频度（权值）为w1w2…wn，试根据该权值序列构造哈夫曼树，
并计算该树的带权路径长度。 
问题输入 
一组数据，第１行为ｎ的值，第２行为ｎ个整数，表示字符的出现频度。 
问题输出 
输出一个整数，表示所构造哈夫曼树的带权路径长度。 
输入样例 
8 
7  19  2  6  32  3  21  10
 
输出样例 
261 

*/

#include <iostream>
using namespace std;

struct Node{
    int weight;
    int parent;
    int lchild;
    int rchild;
};

void select(Node ht[] , int pos , int &s1 , int &s2){
    s1 = 0; //最小
    s2 = 0; //次小

    for(int j = 1 ; j <= pos ; j++){
        if(ht[j].parent == 0){
            if(s1 == 0 || ht[j].weight < ht[s1].weight){
                s2 = s1;
                s1 = j;
            }else if(s2 == 0 || ht[j].weight < ht[s2].weight){
                s2 = j;
            }
        }
    }
}

void CrtHuffmanTree(Node ht[],int w[],int n){
    int m = 2 * n - 1;

    for(int i = 1 ; i <= m ; i++){
        ht[i].weight = 0;
        ht[i].parent = 0;
        ht[i].lchild = 0;
        ht[i].rchild = 0;
    }

    for(int i = 1 ; i <= n ; i++){
        ht[i].weight = w[i];
    }

    //选择，合并n-1次
    for(int i = n + 1 ; i <= m ; i++){
        int s1,s2;
        select(ht,i-1,s1,s2);

        ht[i].weight = ht[s1].weight + ht[s2].weight;

        ht[s1].parent = i;
        ht[s2].parent = i;

        ht[i].lchild = s1;
        ht[i].rchild = s2;
    }
}

int GetWPL(Node ht[], int n){
    int WPL = 0;

    for(int i = 1 ; i <= n ; i++){
        int length = 0;
        int j = i;

        while(ht[j].parent != 0){
            length++;
            j = ht[j].parent;
        }

        WPL += ht[i].weight * length;
    }

    return WPL;
}

int main()
{
    int n;
    cin >> n;

    int w[31];
    Node ht[60];
    for(int i = 1 ; i <= n ; i++){
        cin >> w[i];
    }

    CrtHuffmanTree(ht,w,n);

    cout << GetWPL(ht,n) << endl;

    return 0;
}