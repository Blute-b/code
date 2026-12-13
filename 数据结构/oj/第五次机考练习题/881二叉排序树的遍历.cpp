/*
问题描述
输入一系列整数，建立二叉排序树，并进行前序，中序，后序遍历。
输入格式
输入第一行包括一个整数n(1<=n<=100)。
接下来的一行包括n个整数。
输出格式
将题目所给数据建立一个二叉排序树，并对二叉排序树进行前序、中序和后序遍历。
每种遍历结果输出一行。每行最后一个数据之后有一个空格。
输入中可能有重复元素，但是输出的二叉树遍历序列中重复元素不用输出。
样例输入
5
1 6 5 9 8
样例输出
1 6 5 9 8 
1 5 6 8 9 
5 8 9 6 1
样例说明
无。

*/

#include <iostream>
using namespace std;

struct BiTNode{
    int data;
    BiTNode *lchild;
    BiTNode *rchild;
};

void insert(BiTNode*& root,int x){
    if(root == nullptr){
        root = new BiTNode{x,nullptr,nullptr};
    }else if(x < root->data){
        insert(root->lchild,x);
    }else if(x > root->data){
        insert(root->rchild,x);
    }
}

void preorder(BiTNode* p){
    if(p != nullptr){
        cout << p->data << " ";
        preorder(p->lchild);
        preorder(p->rchild);
    }
}

void inorder(BiTNode* p){
    if(p != nullptr){
        inorder(p->lchild);
        cout << p->data << " ";
        inorder(p->rchild);
    }
}

void postorder(BiTNode* p){
    if(p != nullptr){
        postorder(p->lchild);
        postorder(p->rchild);
        cout << p->data << " ";
    }
}

void destroyTree(BiTNode* p){
    if(p != nullptr){
        destroyTree(p->lchild);
        destroyTree(p->rchild);
        delete p;
    }
}

int main()
{
    int n;
    while(cin >> n){
        BiTNode* root = nullptr;
        for(int i = 0 ; i < n ; i++){
            int x;
            cin >> x;
            insert(root,x);
        }

        preorder(root);
        cout << endl;
        inorder(root);
        cout << endl;
        postorder(root);
        cout << endl;
        destroyTree(root);
    }

    return 0;
}