/*
题目： 二叉树的不同形态 
问题描述 
    给定二叉树T（树深度H<=10，深度从1开始，结点个数N<1024，结点编号1~N）
的层次遍历序列和中序遍历序列，输出T从左向右叶子结点以及二叉树先序和
后序遍历序列。 
输入格式 
    输入共三行：第一行是整数n，表示二叉树中的结点数目；第二行有n个整数，
    表示该二叉树的层次遍历序列；第三行也是n个整数，表示该二叉树的中序遍历
    序列。整数间以空格隔开。 
输出格式 
    输出三行，分别是：从左向右的叶子结点，先序遍历序列，后序遍历序列。结点编号用
空格隔开。 
样例输入 
    7 
3 5 4 2 6 7 1 
2 5 3 6 4 7 1 
样例输出 
2 6 1 
3 5 2 4 6 7 1 
2 5 6 1 7 4 3
*/

#include <iostream>
using namespace std;

int levelOrder[1030];
int inOrder[1030];
int levelPos[1030];
bool isFirst;

struct TriTnode{
    TriTnode* parent;
    TriTnode* lchild;
    int data;
    TriTnode* rhcild;
};

void printLeaves(const TriTnode* node){
    if(node != nullptr){
        if(node->lchild == nullptr && node->rhcild == nullptr){
            if(!isFirst){
                cout << " ";
            }
            cout << node->data;
            isFirst = false;
        }

        printLeaves(node->lchild);
        printLeaves(node->rhcild);
    }
}

void preorder(const TriTnode* node){
    if(node != nullptr){
        if(!isFirst){
            cout << " ";
        }
        cout << node->data;
        isFirst = false;
        preorder(node->lchild);
        preorder(node->rhcild);
    }
}

void postorder(const TriTnode* node){
    if(node != nullptr){
        postorder(node->lchild);
        postorder(node->rhcild);
        if(!isFirst){
            cout << " ";
        }
        cout << node->data;
        isFirst = false;
    }
}

TriTnode* buildTree(int inL,int inR){
    if(inL > inR){
        return nullptr;
    }

    int k = inL;
    for(int i = inL + 1 ; i <= inR ; i++){
        if(levelPos[inOrder[i]] < levelPos[inOrder[k]]){
            k = i;
        }
    }

    int rootVal = inOrder[k];
    TriTnode* node = new TriTnode{nullptr,nullptr,rootVal,nullptr};

    node->lchild = buildTree(inL,k - 1);
    if(node->lchild != nullptr){
        node->lchild->parent = node;
    }

    node->rhcild = buildTree(k + 1 ,inR);
    if(node->rhcild != nullptr){
        node->rhcild->parent = node;
    }

    return node;
}

void destroyTree(TriTnode* node){
    if(node != nullptr){
        destroyTree(node->lchild);
        destroyTree(node->rhcild);
        delete node;
    }
}

int main()
{
    int n;
    cin >> n;

    for(int i = 0 ; i < n ; i++){
        cin >> levelOrder[i];
        levelPos[levelOrder[i]] = i;
    }

    for(int i = 0 ; i < n ; i++){
        cin >> inOrder[i];
    }

    TriTnode* root = buildTree(0,n - 1);
    
    isFirst = true;
    printLeaves(root);
    cout << endl;

    isFirst = true;
    preorder(root);
    cout << endl;

    isFirst = true;
    postorder(root);
    cout << endl;

    destroyTree(root);

    return 0;
}