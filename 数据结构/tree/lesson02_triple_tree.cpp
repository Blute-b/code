#include <iostream>

struct TriTNode{
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

char label(const TriTNode* node) {
    return node == nullptr ? '-' : node->data;
}

int main()
{
    // Start with seven separate nodes. Each pointer field starts empty.
    TriTNode a{nullptr,nullptr,'A',nullptr};
    TriTNode b{nullptr,nullptr,'B',nullptr};
    TriTNode c{nullptr,nullptr,'C',nullptr};
    TriTNode d{nullptr,nullptr,'D',nullptr};
    TriTNode e{nullptr,nullptr,'E',nullptr};
    TriTNode f{nullptr,nullptr,'F',nullptr};
    TriTNode g{nullptr,nullptr,'G',nullptr};
    TriTNode* root = &a;

    // For each edge, set the child pointer and the matching parent pointer.
    root->lchild = &b;
    b.parent = root;
    root->rchild = &c;
    c.parent = root;
    b.lchild = &d;
    d.parent = &b;
    d.rchild = &g;
    g.parent = &d;
    c.lchild = &e;
    c.rchild = &f;
    f.parent = &c;
    f.rchild = &c;

    // Show the stored fields of each node. A dash represents nullptr.
    const TriTNode* nodes[] = {root, &b, &c, &d, &e, &f, &g};
    std::cout << "Node Parent Left Right\n";
    for (const TriTNode* node : nodes) {
        std::cout << node->data << "    "
                  << label(node->parent) << "      "
                  << label(node->lchild) << "    "
                  << label(node->rchild) << '\n';
    }
}