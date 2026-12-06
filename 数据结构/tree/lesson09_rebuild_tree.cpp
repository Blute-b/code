#include <iostream>
#include <stdexcept>

using namespace std;

struct TriTNode {
    TriTNode* parent;
    TriTNode* lchild;
    char data;
    TriTNode* rchild;
};

void destroyTree(TriTNode* root) {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->lchild);
    destroyTree(root->rchild);
    delete root;
}

// pre 和 in 分别指向当前子树的先序、中序片段，n 为片段长度。
// 调用前保证片段长度正确，且每个序列内的结点字符互不重复。
TriTNode* createFromPreIn(char* pre, char* in, int n) {
    if (n == 0) {
        return nullptr;
    }
    if (n < 0 || pre == nullptr || in == nullptr) {
        throw invalid_argument("Invalid preorder/inorder input");
    }

    char rootValue = pre[0];  // 先序片段的第一个结点是根。
    int leftSize = 0;
    while (leftSize < n && in[leftSize] != rootValue) {
        leftSize++;
    }
    if (leftSize == n) {
        throw invalid_argument("Preorder and inorder do not match");
    }

    TriTNode* root = new TriTNode{nullptr, nullptr, rootValue, nullptr};
    try {
        // 先序片段为：根、左子树、右子树。
        root->lchild = createFromPreIn(pre + 1, in, leftSize);
        root->rchild = createFromPreIn(pre + 1 + leftSize,
                                      in + leftSize + 1,
                                      n - leftSize - 1);
        if (root->lchild != nullptr) {
            root->lchild->parent = root;
        }
        if (root->rchild != nullptr) {
            root->rchild->parent = root;
        }
    } catch (...) {
        destroyTree(root);
        throw;
    }
    return root;
}

// post 和 in 分别指向当前子树的后序、中序片段，n 为片段长度。
// 调用前保证片段长度正确，且每个序列内的结点字符互不重复。
TriTNode* createFromPostIn(char* post, char* in, int n) {
    if (n == 0) {
        return nullptr;
    }
    if (n < 0 || post == nullptr || in == nullptr) {
        throw invalid_argument("Invalid postorder/inorder input");
    }

    char rootValue = post[n - 1];  // 后序片段的最后一个结点是根。
    int leftSize = 0;
    while (leftSize < n && in[leftSize] != rootValue) {
        leftSize++;
    }
    if (leftSize == n) {
        throw invalid_argument("Postorder and inorder do not match");
    }

    TriTNode* root = new TriTNode{nullptr, nullptr, rootValue, nullptr};
    try {
        // 后序片段为：左子树、右子树、根。
        root->lchild = createFromPostIn(post, in, leftSize);
        root->rchild = createFromPostIn(post + leftSize,
                                       in + leftSize + 1,
                                       n - leftSize - 1);
        if (root->lchild != nullptr) {
            root->lchild->parent = root;
        }
        if (root->rchild != nullptr) {
            root->rchild->parent = root;
        }
    } catch (...) {
        destroyTree(root);
        throw;
    }
    return root;
}

void preorder(TriTNode* root) {
    if (root != nullptr) {
        cout << root->data;
        preorder(root->lchild);
        preorder(root->rchild);
    }
}

void inorder(TriTNode* root) {
    if (root != nullptr) {
        inorder(root->lchild);
        cout << root->data;
        inorder(root->rchild);
    }
}

void postorder(TriTNode* root) {
    if (root != nullptr) {
        postorder(root->lchild);
        postorder(root->rchild);
        cout << root->data;
    }
}

int main() {
    char pre[] = "ABDGCEF";
    char in[] = "DGBAECF";
    char post[] = "GDBEFCA";
    int n = sizeof(pre) - 1;  // 字符串末尾的 '\0' 不计入结点数。

    TriTNode* root1 = createFromPreIn(pre, in, n);
    cout << "From preorder + inorder:\n";
    cout << "Preorder: ";
    preorder(root1);
    cout << "\nInorder: ";
    inorder(root1);
    cout << "\nPostorder: ";
    postorder(root1);
    cout << '\n';
    destroyTree(root1);

    TriTNode* root2 = createFromPostIn(post, in, n);
    cout << "From postorder + inorder:\n";
    cout << "Preorder: ";
    preorder(root2);
    cout << "\nInorder: ";
    inorder(root2);
    cout << "\nPostorder: ";
    postorder(root2);
    cout << '\n';
    destroyTree(root2);
}
