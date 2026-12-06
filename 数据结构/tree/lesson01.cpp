#include <iostream>

struct BiTNode {
    char data;
    BiTNode* lchild;
    BiTNode* rchild;
};

struct TriTNode {
    char data;
    TriTNode* lchild;
    TriTNode* rchild;
    TriTNode* parent;
};

int main() {
    // Build the same tree twice: A has children B and C, and B has right child D.
    BiTNode a{'A', nullptr, nullptr};
    BiTNode b{'B', nullptr, nullptr};
    BiTNode c{'C', nullptr, nullptr};
    BiTNode d{'D', nullptr, nullptr};

    BiTNode* root = &a;
    root->lchild = &b;
    root->rchild = &c;
    b.rchild = &d;

    std::cout << "BiTNode A.left: " << root->lchild->data << '\n';
    std::cout << "BiTNode A.left.right: " << root->lchild->rchild->data << '\n';
    std::cout << std::boolalpha;
    std::cout << "BiTNode B.left is null: " << (b.lchild == nullptr) << '\n';

    TriTNode a3{'A', nullptr, nullptr, nullptr};
    TriTNode b3{'B', nullptr, nullptr, nullptr};
    TriTNode c3{'C', nullptr, nullptr, nullptr};
    TriTNode d3{'D', nullptr, nullptr, nullptr};

    a3.lchild = &b3;
    b3.parent = &a3;
    a3.rchild = &c3;
    c3.parent = &a3;
    b3.rchild = &d3;
    d3.parent = &b3;

    std::cout << "TriTNode D.parent: " << d3.parent->data << '\n';
    std::cout << "TriTNode D.parent.parent: " << d3.parent->parent->data << '\n';
    std::cout << "TriTNode A.parent is null: " << (a3.parent == nullptr) << '\n';

    // Exercise: Add E as the left child of C in the TriTNode tree.
    // Print E's parent and the root's right child's left child.
}
