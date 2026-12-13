/*
题目： 相同二叉排序树
问题描述
    判断两序列是否为同一二叉排序树序列。
输入格式
    数据有多组。每组数据第一行是一个数n，(1<=n<=20) 
    表示有n个需要判断，n=0 的时候输入结束。
    接下去一行是一个序列，序列长度小于10，包含(0~9)的数字，
    没有重复数字，根据这个序列可以构造出一颗二叉排序树。
    接下去的n行有n个序列，每个序列格式跟第一个序列一样，
    请判断这两个序列是否能组成同一颗二叉排序树。
输出格式
    如果二叉排序树相同则输出YES，否则输出NO
样例输入
    2
    567432
    543267
    576342
    0
样例输出
    YES
    NO
样例说明
    无
*/

#include <iostream>
#include <string>
using namespace std;

struct BiTNode{
    char data;
    BiTNode* lchild;
    BiTNode* rchild;
};

void insert(BiTNode*& root,char x){
    if(root == nullptr){
        root = new BiTNode{x,nullptr,nullptr};
    }else if(x < root->data){
        insert(root->lchild,x);
    }else if(x > root->data){
        insert(root->rchild,x);
    }
}

int issametree(BiTNode* t1, BiTNode* t2){
    if(t1 == nullptr && t2 == nullptr){
        return 1;
    }else if(t1 == nullptr || t2 == nullptr){
        return 0;
    }else if(t1->data != t2->data){
        return 0;
    }else{
        int same1 = issametree(t1->lchild,t2->lchild);
        int same2 = issametree(t1->rchild,t2->rchild);
        return (same1 && same2);
    }
}

int main()
{
    int n;
    while(cin >> n && n != 0){
        string a;
        cin >> a;

        BiTNode* tree = nullptr;
        for(char ch : a){
            insert(tree,ch);
        }

        for(int i = 0 ; i < n ; i++){
            string seq;
            cin >> seq;

            BiTNode* treee = nullptr;
            for(char ch : seq){
                insert(treee,ch);
            }

            if(issametree(tree,treee)){
                cout << "YES\n";
            }else{
                cout << "NO\n";
            }
        }
    }

    return 0;
}