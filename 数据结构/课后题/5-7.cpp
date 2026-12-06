//求二叉树中第一条最长的路径长度，并输出此路径上各节点的值

#include <iostream>
#include <string>

using namespace std;

struct BiTNode {
    char data;
    BiTNode* lchild;
    BiTNode* rchild;
};

void findLongestPath(const BiTNode* node, string& currentPath, string& longestPath) {
    if (node == nullptr) {
        return;
    }

    currentPath += node->data;

    if (node->lchild == nullptr && node->rchild == nullptr) {

        if (currentPath.length() > longestPath.length()) {
            longestPath = currentPath;
        }
    } else {
        findLongestPath(node->lchild, currentPath, longestPath);
        findLongestPath(node->rchild, currentPath, longestPath);
    }

    currentPath.pop_back();
}

int main() {
    BiTNode g{'G', nullptr, nullptr};
    BiTNode d{'D', nullptr, &g};
    BiTNode b{'B', &d, nullptr};
    BiTNode e{'E', nullptr, nullptr};
    BiTNode f{'F', nullptr, nullptr};
    BiTNode c{'C', &e, &f};
    BiTNode a{'A', &b, &c};

    string currentPath;
    string longestPath;
    findLongestPath(&a, currentPath, longestPath);

    cout << "Length: ";
    if (longestPath.empty()) {
        cout << 0;
    } else {
        cout << longestPath.length() - 1;
    }
    cout << '\n';

    cout << "Path:";
    for (char value : longestPath) {
        cout << ' ' << value;
    }
    cout << '\n';
    return 0;
}
