#include <iostream>
#include <string>
using namespace std;

struct BitNode{
    char data;
    BitNode* lchild;
    BitNode* rchild;
};

void insert(BitNode*& root,char x){
    if(root == nullptr){
        root = new BitNode{x,nullptr,nullptr};
    }else if(x < root->data){
        insert(root->lchild,x);
    }else if(x > root->data){
        insert(root->rchild,x);
    }
}

int issametree(BitNode* t1,BitNode* t2){
    if(t1 == nullptr && t2 == nullptr){
        return 1;
    }else if(t1 == nullptr || t2 == nullptr){
        return 0;
    }else if(t1->data != t2->data){
        return 0;
    }else{
        int same1 = issametree(t1->rchild,t2->rchild);
        int same2 = issametree(t1->lchild,t2->lchild);
        return (same1 && same2);
    }
}

int main()
{
    int n;
    while(cin >> n && n != 0){
        string a;
        cin >> a;

        BitNode* tree = nullptr;
        for(char ch : a){
            insert(tree,ch);
        }

        for(int i = 0 ; i < n ; i++){
            string seq;
            cin >> seq;

            BitNode* treee = nullptr;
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