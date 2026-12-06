#include <iostream>

using namespace std;

enum PointerTag { Link = 0, Thread = 1 };

struct BiThrNode {
    char data;
    BiThrNode* lchild;
    BiThrNode* rchild;
    PointerTag LTag;
    PointerTag RTag;
};

// 访问当前结点 p。pre 始终保存刚刚访问过的结点。
// & 使这个函数能更新调用者的 pre 指针。
void visitAndThread(BiThrNode* p, BiThrNode*& pre) {
    if (p->lchild == nullptr) {
        p->LTag = Thread;
        p->lchild = pre;  // 当前结点的前驱是 pre。
    }
    if (pre != nullptr && pre->rchild == nullptr) {
        pre->RTag = Thread;
        pre->rchild = p;  // 前一个结点的后继是当前结点。
    }
    pre = p;
}

// 三个线索化函数均用于尚未线索化的普通二叉树。
// 先序：访问根，再处理左子树、右子树。
void PreThreading(BiThrNode* p, BiThrNode*& pre) {
    if (p == nullptr) {
        return;
    }
    visitAndThread(p, pre);
    // 线索化可能已经改变了空指针，只沿真实的孩子指针递归。
    if (p->LTag == Link) {
        PreThreading(p->lchild, pre);
    }
    if (p->RTag == Link) {
        PreThreading(p->rchild, pre);
    }
}

// 中序：处理左子树，访问根，再处理右子树。
void InThreading(BiThrNode* p, BiThrNode*& pre) {
    if (p == nullptr) {
        return;
    }
    if (p->LTag == Link) {
        InThreading(p->lchild, pre);
    }
    visitAndThread(p, pre);
    if (p->RTag == Link) {
        InThreading(p->rchild, pre);
    }
}

// 后序：处理左子树、右子树，最后访问根。
void PostThreading(BiThrNode* p, BiThrNode*& pre) {
    if (p == nullptr) {
        return;
    }
    if (p->LTag == Link) {
        PostThreading(p->lchild, pre);
    }
    if (p->RTag == Link) {
        PostThreading(p->rchild, pre);
    }
    visitAndThread(p, pre);
}

// 本例采用无头结点的线索树，末结点的空右指针表示没有后继。
void finishThreading(BiThrNode* pre) {
    if (pre != nullptr && pre->rchild == nullptr) {
        pre->RTag = Thread;
    }
    // 若末结点原来有右孩子，要保留孩子指针。
}

// 用独立的结点数组建出 A 到 G，每种线索化使用自己的一棵树。
void buildExample(BiThrNode nodes[]) {
    for (int i = 0; i < 7; i++) {
        nodes[i] = {char('A' + i), nullptr, nullptr, Link, Link};
    }
    nodes[0].lchild = &nodes[1];  // A -> B
    nodes[0].rchild = &nodes[2];  // A -> C
    nodes[1].lchild = &nodes[3];  // B -> D
    nodes[3].rchild = &nodes[6];  // D -> G
    nodes[2].lchild = &nodes[4];  // C -> E
    nodes[2].rchild = &nodes[5];  // C -> F
}

char label(BiThrNode* p) {
    return p == nullptr ? '-' : p->data;
}

// 按结点名 A 到 G 输出字段，方便对照图检查每条线索。
void printThreads(BiThrNode nodes[]) {
    cout << "Node LTag Left RTag Right\n";
    for (int i = 0; i < 7; i++) {
        cout << nodes[i].data << "    "
             << nodes[i].LTag << "    " << label(nodes[i].lchild) << "    "
             << nodes[i].RTag << "    " << label(nodes[i].rchild) << '\n';
    }
    cout << '\n';
}

int main() {
    // 每次线索化前，都把 pre 设为空，并从尚未线索化的树开始。
    BiThrNode preNodes[7];
    buildExample(preNodes);
    BiThrNode* pre = nullptr;
    PreThreading(&preNodes[0], pre);
    finishThreading(pre);
    cout << "Preorder threading (ABDGCEF)\n";
    printThreads(preNodes);

    BiThrNode inNodes[7];
    buildExample(inNodes);
    pre = nullptr;
    InThreading(&inNodes[0], pre);
    finishThreading(pre);
    cout << "Inorder threading (DGBAECF)\n";
    printThreads(inNodes);

    BiThrNode postNodes[7];
    buildExample(postNodes);
    pre = nullptr;
    PostThreading(&postNodes[0], pre);
    finishThreading(pre);
    cout << "Postorder threading (GDBEFCA)\n";
    printThreads(postNodes);
}
