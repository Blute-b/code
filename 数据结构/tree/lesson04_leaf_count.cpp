#include <iostream>

struct TriTNode {
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

// 算法一：按先序遍历，用同一个计数器累加。
int leafCount1 = 0;

void countLeavesPreorder(const TriTNode* node) {
    if(node != NULL){
        if(node->lchild == NULL && node->rchild == NULL){
            leafCount1++;
        }
        countLeavesPreorder(node->lchild);
        countLeavesPreorder(node->rchild);
    }
}

// 算法二：每次调用返回当前子树的叶子数。
int countLeaves(const TriTNode* node) {
    int leafCount2 = 0;
    if(node == NULL) leafCount2 = 0;
    else{
        if(node->lchild == NULL && node->rchild == NULL){
            leafCount2 = 1;
        }else{
            leafCount2 = countLeaves(node->lchild) + countLeaves(node->rchild);
        }
    }

    return leafCount2;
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

    countLeavesPreorder(root);
    std::cout << "Algorithm 1: " << leafCount1 << '\n';
    std::cout << "Algorithm 2: " << countLeaves(root) << '\n';
}
