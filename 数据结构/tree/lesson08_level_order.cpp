#include <iostream>
#include <queue>

using namespace std;

struct TriTNode {
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

// 从上到下、每层从左到右访问二叉树。
void levelOrder(TriTNode* root) {
    if (root == nullptr) {
        return;
    }

    // 队列中保存等待访问的结点地址，先入队的结点先访问。
    queue<TriTNode*> q;
    q.push(root);

    while (!q.empty()) {
        TriTNode* p = q.front();  // 取得队头指针。
        q.pop();                  // 移除队头元素。
        cout << p->data;

        // 左孩子先入队，右孩子随后入队。
        if (p->lchild != nullptr) {
            q.push(p->lchild);
        }
        if (p->rchild != nullptr) {
            q.push(p->rchild);
        }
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

    cout << "Level order: ";
    levelOrder(root);
    cout << '\n';
}
