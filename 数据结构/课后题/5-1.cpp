//统计二叉树的叶子节点个数

#include <iostream>

struct BiTNode {
    char data;
    BiTNode* lchild;
    BiTNode* rchild;
};

int countLeaves(const BiTNode* node) {
    if (node == nullptr) {
        return 0;
    }
    if (node->lchild == nullptr && node->rchild == nullptr) {
        return 1;
    }
    return countLeaves(node->lchild) + countLeaves(node->rchild);
}

int main() {
    BiTNode g{'G', nullptr, nullptr};
    BiTNode d{'D', nullptr, &g};
    BiTNode b{'B', &d, nullptr};
    BiTNode e{'E', nullptr, nullptr};
    BiTNode f{'F', nullptr, nullptr};
    BiTNode c{'C', &e, &f};
    BiTNode a{'A', &b, &c};

    std::cout << countLeaves(&a) << '\n';
    return 0;
}
