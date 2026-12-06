#include <iostream>
#include <string>
using namespace std;

struct tritnode{
    tritnode* parent;
    tritnode* lchild;
    char data;
    tritnode* rchild;
};

string pre,in;

void postorder(const tritnode* node){
    if(node != nullptr){
        postorder(node->lchild);
        postorder(node->rchild);
        cout << node->data;
    }
}

tritnode* buildtree(int prer,int prel,int inr,int inl){
    if(prer > prel){
        return nullptr;
    }

    char rootval = pre[prel];
    tritnode* node = new tritnode{nullptr,nullptr,rootval,nullptr};

    int k = inl;
    for(int i = inl ; i <= inr ; i++){
        if(in[i] == rootval){
            k = i;
            break;
        }
    }

    int leftlen = k - inl;

    node->lchild = buildtree(prel + 1,prel + leftlen,inl,k - 1);
    if(node->lchild != nullptr){
        node->lchild->parent = node;
    }

    node->rchild = buildtree(prel + leftlen + 1,prer,k + 1,inr);
    if(node->rchild != nullptr){
        node->rchild->parent = node;
    }
}

int main()
{
    cin >> pre >> in;

    int n = pre.length();

    tritnode* root = buildtree(0,n - 1,0,n - 1);

    postorder(root);
    cout << endl;

    return 0;
}