/*
题目： 二叉排序树之父结点
问题描述
    给你N个关键字值各不相同的节点，要求你按顺序
    插入一个初始为空树的二叉排序树中，每次插入成功
    后，求相应的父亲节点的关键字值，如果没有父亲节
    点，则输出-1。
输入格式
    测试数据有两行。第一行是一个数字 N (N<=100)，
    表示待插入的节点数。第二行是 N 个互不相同的
    正整数，表示要顺序插入节点的关键字值，这些值
    不超过 10^8。
输出格式
    输出共N行，每次插入节点后，输出该节点对应的父
    亲节点的关键字值。
样例输入
    5
    2 5 1 3 4
样例输出
    -1
    2
    2
    5
    3
样例说明
    无。
*/

#include <iostream>
using namespace std;

struct TriTNode{
    int data;
    TriTNode *lchild;
    TriTNode *rchild;
    TriTNode *parent;
};

void insert(TriTNode*& root,int x,TriTNode* p){
    if(root == nullptr){
        root = new TriTNode{x,nullptr,nullptr,p};
        if(root->parent == nullptr){
            cout << -1 << endl;
        }else{
            cout << root->parent->data << endl;
        }
    }else if(x < root->data){
        insert(root->lchild,x,root);
    }else if(x > root->data){
        insert(root->rchild,x,root);
    }
}

int main()
{
    int n;
    cin >> n;

    TriTNode* root = nullptr;
    for(int i = 0 ; i < n ; i++){
        int x;
        cin >> x;
        insert(root,x,nullptr);
    }

    return 0;
}