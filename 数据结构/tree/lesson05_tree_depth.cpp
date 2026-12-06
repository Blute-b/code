#include <iostream>

using namespace std;

struct TriTNode {
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

//后序遍历求树的深度
int PosttreeDepth(TriTNode* node) {
    int left_height,right_height,max;
    if(node != NULL){
        left_height = PosttreeDepth(node->lchild);
        right_height = PosttreeDepth(node->rchild);
        max = left_height > right_height ? left_height : right_height;
        return(max + 1);
    }else return(0);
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

    cout << "Tree depth: " << PosttreeDepth(root) << '\n';
}
