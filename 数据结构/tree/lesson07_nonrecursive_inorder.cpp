#include <iostream>
#include <stack>

using namespace std;

struct TriTNode {
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

// 用栈实现中序遍历，输出结点数据。
void inorderIterative(TriTNode* root) {
   stack<TriTNode*> s;
   TriTNode* p = root;

   while(p != nullptr || !s.empty()){
    if(p != nullptr){
        s.push(p);
        p = p->lchild;
    }else{
        p = s.top();
        s.pop();
        cout << p->data;
        p = p->rchild;
    }
   }
}

int main() {
    // 沿用上一节的 A 到 G。
    TriTNode a{nullptr, nullptr, 'A', nullptr};
    TriTNode b{nullptr, nullptr, 'B', nullptr};
    TriTNode c{nullptr, nullptr, 'C', nullptr};
    TriTNode d{nullptr, nullptr, 'D', nullptr};
    TriTNode e{nullptr, nullptr, 'E', nullptr};
    TriTNode f{nullptr, nullptr, 'F', nullptr};
    TriTNode g{nullptr, nullptr, 'G', nullptr};
    TriTNode* root = &a;

    a.lchild = &b;
    b.parent = &a;
    a.rchild = &c;
    c.parent = &a;

    b.lchild = &d;
    d.parent = &b;
    d.rchild = &g;
    g.parent = &d;

    c.lchild = &e;
    e.parent = &c;
    c.rchild = &f;
    f.parent = &c;

    cout << "Inorder: ";
    inorderIterative(root);
    cout << '\n';
}
