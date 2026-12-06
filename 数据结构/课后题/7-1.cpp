#include <iostream>
using namespace std;

// ==================== 第(1)题：折半查找的递归算法 ====================
int binarySearch(int a[], int low, int high, int key) {
    if (low > high) return -1;
    int mid = (low + high) / 2;
    if (a[mid] == key) return mid;
    if (key < a[mid]) return binarySearch(a, low, mid - 1, key);
    return binarySearch(a, mid + 1, high, key);
}

// ==================== 第(2)题：判别给定二叉树是否为二叉排序树 ====================
struct TreeNode {
    int data;
    TreeNode* lchild;
    TreeNode* rchild;
};

TreeNode* newTreeNode(int val) {
    TreeNode* node = new TreeNode;
    node->data = val;
    node->lchild = NULL;
    node->rchild = NULL;
    return node;
}

// 中序遍历判断：利用 pre 记录前一个访问的结点
bool isBST(TreeNode* T, TreeNode*& pre) {
    if (T == NULL) return true;
    if (!isBST(T->lchild, pre)) return false;
    if (pre != NULL && T->data <= pre->data) return false;
    pre = T;
    return isBST(T->rchild, pre);
}

// ==================== 第(4)题：二叉排序树非递归查找与插入(带count) ====================
struct BSTNode {
    BSTNode* llink;
    int data;
    int count;
    BSTNode* rlink;
};

void searchInsertBST(BSTNode*& T, int x) {
    BSTNode* p = T;
    BSTNode* f = NULL;  // 记录 p 的双亲结点

    while (p != NULL) {
        if (p->data == x) {
            p->count++;  // 找到，计数加 1
            return;
        }
        f = p;
        if (x < p->data) {
            p = p->llink;
        } else {
            p = p->rlink;
        }
    }

    // 未找到，新建结点并插入
    BSTNode* s = new BSTNode;
    s->data = x;
    s->count = 1;
    s->llink = NULL;
    s->rlink = NULL;

    if (f == NULL) {
        T = s;
    } else if (x < f->data) {
        f->llink = s;
    } else {
        f->rlink = s;
    }
}

void inorderBST(BSTNode* T) {
    if (T == NULL) return;
    inorderBST(T->llink);
    cout << T->data << "(" << T->count << ") ";
    inorderBST(T->rlink);
}

// ==================== 第(6)题：链地址法散列表的插入与删除 ====================
const int M = 7;  // 散列表表长

struct HashNode {
    int key;
    HashNode* next;
};

int H(int k) {
    return k % M;
}

bool insertHash(HashNode* HT[], int k) {
    int idx = H(k);
    HashNode* p = HT[idx];
    while (p != NULL) {
        if (p->key == k) return false;  // 已存在，不重复插入
        p = p->next;
    }
    HashNode* s = new HashNode;
    s->key = k;
    s->next = HT[idx];
    HT[idx] = s;
    return true;
}

bool deleteHash(HashNode* HT[], int k) {
    int idx = H(k);
    HashNode* p = HT[idx];
    HashNode* pre = NULL;

    while (p != NULL && p->key != k) {
        pre = p;
        p = p->next;
    }
    if (p == NULL) return false;  // 未找到

    if (pre == NULL) {
        HT[idx] = p->next;
    } else {
        pre->next = p->next;
    }
    delete p;
    return true;
}

void printHash(HashNode* HT[]) {
    for (int i = 0; i < M; i++) {
        cout << "[" << i << "]: ";
        HashNode* p = HT[i];
        while (p != NULL) {
            cout << p->key << " -> ";
            p = p->next;
        }
        cout << "NULL" << endl;
    }
}

// ==================== 主函数：依次调用并输出结果 ====================
int main() {
    // 1. 测试折半查找递归算法
    cout << "=== 第(1)题：折半查找递归算法 ===" << endl;
    int a[] = {3, 4, 5, 7, 24, 30, 42, 54, 63, 72, 87, 95};
    int n = 12;
    cout << "查找 54，下标为：" << binarySearch(a, 0, n - 1, 54) << endl;
    cout << "查找 90，下标为：" << binarySearch(a, 0, n - 1, 90) << endl;
    cout << endl;

    // 2. 测试判别二叉排序树
    cout << "=== 第(2)题：判别是否为二叉排序树 ===" << endl;
    TreeNode* t1 = newTreeNode(10);
    t1->lchild = newTreeNode(5);
    t1->rchild = newTreeNode(15);
    TreeNode* pre1 = NULL;
    cout << "树 t1 是否为二叉排序树：" << (isBST(t1, pre1) ? "是" : "否") << endl;

    TreeNode* t2 = newTreeNode(10);
    t2->lchild = newTreeNode(20);
    t2->rchild = newTreeNode(15);
    TreeNode* pre2 = NULL;
    cout << "树 t2 是否为二叉排序树：" << (isBST(t2, pre2) ? "是" : "否") << endl;
    cout << endl;

    // 3. 测试第(4)题：非递归查找与插入(带count)
    cout << "=== 第(4)题：二叉排序树非递归查找与插入 ===" << endl;
    BSTNode* root = NULL;
    int nums[] = {12, 7, 17, 7, 12, 12, 20};
    for (int i = 0; i < 7; i++) {
        searchInsertBST(root, nums[i]);
    }
    cout << "中序遍历结果 值(次数)：";
    inorderBST(root);
    cout << endl << endl;

    // 4. 测试第(6)题：链地址法散列表插入与删除
    cout << "=== 第(6)题：链地址法散列表插入与删除 ===" << endl;
    HashNode* HT[M];
    for (int i = 0; i < M; i++) HT[i] = NULL;

    int keys[] = {10, 17, 24, 5, 12, 19};
    for (int i = 0; i < 6; i++) {
        insertHash(HT, keys[i]);
    }
    cout << "插入 {10, 17, 24, 5, 12, 19} 后：" << endl;
    printHash(HT);

    deleteHash(HT, 17);
    deleteHash(HT, 5);
    cout << "删除 17 和 5 后：" << endl;
    printHash(HT);

    return 0;
}