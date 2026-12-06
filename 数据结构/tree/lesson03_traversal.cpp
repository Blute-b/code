#include <iostream>

struct TriTNode {
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

void preorder(const TriTNode* node) {
    if(node != NULL){
        std::cout << node->data;
        preorder(node->lchild);
        preorder(node->rchild);
    }
}

void inorder(const TriTNode* node) {
    if(node != NULL){
        inorder(node->lchild);
        std::cout << node->data;
        inorder(node->rchild);
    }
}

void postorder(const TriTNode* node) {
    if(node != NULL){
        postorder(node->lchild);
        postorder(node->rchild);
        std::cout << node->data;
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

    std::cout << "Preorder: ";
    preorder(root);
    std::cout << '\n';

    std::cout << "Inorder: ";
    inorder(root);
    std::cout << '\n';

    std::cout << "Postorder: ";
    postorder(root);
    std::cout << '\n';
}
