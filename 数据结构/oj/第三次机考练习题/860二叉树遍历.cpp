/*
题目：二叉树遍历
问题描述
给定一棵二叉树的先序遍历和中序遍历序列，求其后序遍历序列。
输入格式
	输入数据有两行，为两个字符串，其长度n均小于等于26。
    第一行为先序遍历序列，第二行为中序遍历序列。
    二叉树中的结点名称以大写字母表示：A，B，C....最多26个结点。
输出格式
	在一行上输出后序遍历序列。
样例输入
	ABC
    BAC
样例输出
	BCA

*/

#include <iostream>
#include <string>
using namespace std;

string pre,in;

struct TriTNode{
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

void preorder(const TriTNode* node){
    if(node != nullptr){
        cout << node->data;
        preorder(node->lchild);
        preorder(node->rchild);
    }
}

void inorder(const TriTNode* node){
    if(node != nullptr){
        inorder(node->lchild);
        cout << node->data;
        inorder(node->rchild);
    }
}

void postorder(const TriTNode* node){
    if(node != nullptr){
        postorder(node->lchild);
        postorder(node->rchild);
        cout << node->data;
    }
}

TriTNode* buildTree(int preL,int preR,int inL,int inR){
    if(preL > preR){
        return nullptr;
    }

    char rootVal = pre[preL];
    TriTNode* node = new TriTNode{nullptr,nullptr,rootVal,nullptr};

    int k = inL;
    for(int i = inL ; i <= inR ; i++){
        if(in[i] == rootVal){
            k = i;
            break;
        }
    }

    int leftLen = k - inL;
    
    node->lchild = buildTree(preL + 1,preL + leftLen,inL,k - 1);
    if(node->lchild != nullptr){
        node->lchild->parent = node;
    }
    
    node->rchild = buildTree(preL + leftLen + 1,preR,k + 1,inR);
    if(node->rchild != nullptr){
        node->rchild->parent = node;
    }

    return node;
}

void destroyTree(TriTNode* node){
    if(node != nullptr){
        destroyTree(node->lchild);
        destroyTree(node->rchild);
        delete node;
    }
}

int main()
{
    if(cin >> pre >> in){
        int n = pre.length();

        TriTNode* root = buildTree(0,n - 1,0,n - 1);

        postorder(root);
        cout << endl;

        destroyTree(root);
    }

    return 0;
}