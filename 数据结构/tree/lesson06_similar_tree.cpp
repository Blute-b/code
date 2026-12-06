#include <iostream>

using namespace std;

struct TriTNode {
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

// 判断两棵子树是否相似。相似返回 1，否则返回 0。
int Like(TriTNode* t1, TriTNode* t2) {
    int like1,like2;
    if(t1 == NULL && t2 == NULL) return 1;
    else if(t1 == NULL || t2 == NULL) return 0;
    else{
        like1 = Like(t1->lchild,t2->lchild);
        like2 = Like(t1->rchild,t2->rchild);
        return (like1 && like2);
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


    // 第二棵树的结构相同，用不同字符作为数据。
    TriTNode a2{nullptr, nullptr, 'H', nullptr};
    TriTNode b2{nullptr, nullptr, 'I', nullptr};
    TriTNode c2{nullptr, nullptr, 'J', nullptr};
    TriTNode d2{nullptr, nullptr, 'K', nullptr};
    TriTNode e2{nullptr, nullptr, 'L', nullptr};
    TriTNode f2{nullptr, nullptr, 'M', nullptr};
    TriTNode g2{nullptr, nullptr, 'N', nullptr};
    TriTNode* root2 = &a2;

    a2.lchild = &b2;
    b2.parent = &a2;
    a2.rchild = &c2;
    c2.parent = &a2;

    b2.lchild = &d2;
    d2.parent = &b2;
    d2.rchild = &g2;
    g2.parent = &d2;

    c2.lchild = &e2;
    e2.parent = &c2;
    c2.rchild = &f2;
    f2.parent = &c2;

    cout << "Same structure (expected 1): " << Like(root, root2) << '\n';
    cout << "Both empty (expected 1): " << Like(nullptr, nullptr) << '\n';
    cout << "One empty (expected 0): " << Like(root, nullptr) << '\n';

    // 仅把第二棵树 K 的右孩子 N 改成左孩子，结点数和深度保持相同。
    d2.rchild = nullptr;
    d2.lchild = &g2;
    cout << "Different structure (expected 0): " << Like(root, root2) << '\n';
}
