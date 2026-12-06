//交换二叉树每个节点的左孩子和右孩子

#include <iostream>

using namespace std;

struct BiTNode {
    char data;
    BiTNode* lchild;
    BiTNode* rchild;
};

void mirrorTree(BiTNode* node) {
    if (node == nullptr) {
        return;
    }

    BiTNode* temp = node->lchild;
    node->lchild = node->rchild;
    node->rchild = temp;
    mirrorTree(node->lchild);
    mirrorTree(node->rchild);
}

void printPreorder(const BiTNode* node) {
    if (node == nullptr) {
        return;
    }

    cout << ' ' << node->data;
    printPreorder(node->lchild);
    printPreorder(node->rchild);
}

int main() {
    BiTNode g{'G', nullptr, nullptr};
    BiTNode d{'D', nullptr, &g};
    BiTNode b{'B', &d, nullptr};
    BiTNode e{'E', nullptr, nullptr};
    BiTNode f{'F', nullptr, nullptr};
    BiTNode c{'C', &e, &f};
    BiTNode a{'A', &b, &c};

    cout << "Before:";
    printPreorder(&a);
    cout << '\n';

    mirrorTree(&a);

    cout << "After:";
    printPreorder(&a);
    cout << '\n';
    return 0;
}
