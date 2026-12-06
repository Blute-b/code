//计算二叉树的最大宽度(二叉树的最大宽度是指二叉树中所有层中节点个数的最大值)

#include <iostream>

using namespace std;

struct BiTNode {
    char data;
    BiTNode* lchild;
    BiTNode* rchild;
};


int countNodesAtLevel(const BiTNode* node, int level) {
    if (node == nullptr) {
        return 0;
    }
    if (level == 1) {
        return 1;
    }

    int leftCount = countNodesAtLevel(node->lchild, level - 1);
    int rightCount = countNodesAtLevel(node->rchild, level - 1);
    return leftCount + rightCount;
}

int maxWidth(const BiTNode* root) {
    int widest = 0;

    for (int level = 1; ; ++level) {
        int count = countNodesAtLevel(root, level);
        if (count == 0) {
            break;
        }
        if (count > widest) {
            widest = count;
        }
    }

    return widest;
}

int main() {
    BiTNode g{'G', nullptr, nullptr};
    BiTNode d{'D', nullptr, &g};
    BiTNode b{'B', &d, nullptr};
    BiTNode e{'E', nullptr, nullptr};
    BiTNode f{'F', nullptr, nullptr};
    BiTNode c{'C', &e, &f};
    BiTNode a{'A', &b, &c};

    cout << maxWidth(&a) << '\n';
    return 0;
}
