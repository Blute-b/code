/*
题目： 二叉排序树的判定
问题描述
    给定一个二叉树，判断其是否是一个有效的二叉排序树。
    假设一个二叉排序树具有如下特征：
    结点的左子树只包含小于当前结点的数。
    结点的右子树只包含大于当前结点的数。
    所有左子树和右子树自身必须是二叉排序树。
输入格式
    第一行两个数 n, root，分别表示二叉树有 n 个结点，
    第 root 个结点是二叉树的根。接下来共 n 行，
    第 i 行三个数 val_i, left_i, right_i，
    分别表示第 i 个结点的值 val 是 val_i，
    左儿子 left 是第 left_i 个结点，
    右儿子 right 是第 right_i 个结点。
    节点 0 表示空。
    1<=n<=100000，保证是合法的二叉树。
输出格式
    输出"true"如果给定二叉树是二叉排序树，
    否则输出"false"
样例输入
    5 1
    5 2 3
    1 0 0
    3 4 5
    4 0 0
    6 0 0
样例输出
    false
*/

/*
思路（结合PPT中序遍历的非递归实现）：
    二叉排序树的中序遍历序列一定是严格递增的。
    因为 n 最大可达 100000，若二叉树退化为单支链，
    递归遍历可能栈溢出，
    因此采用PPT中的非递归中序遍历（利用栈），
    边遍历边检查当前结点值是否严格大于前驱结点值。
*/

#include <iostream>
#include <stack>
using namespace std;

struct TreeNode{
    long long val;
    TreeNode* lchild;
    TreeNode* rchild;
};

bool isValidBST(TreeNode* root){
    stack<TreeNode*> st;
    TreeNode* p = root;
    bool hasPrev = false;
    long long preVal = 0;

    while(p != nullptr || !st.empty()){
        if(p != nullptr){
            st.push(p);
            p = p->lchild;
        }else{
            p = st.top();
            st.pop();

            if(hasPrev && p->val <= preVal){
                return false;
            }
            preVal = p->val;
            hasPrev = true;

            p = p->rchild;
        }
    }

    return true;
}

int main()
{
    int n,root;
    while(cin >> n >> root){
        TreeNode* nodes = new TreeNode[n + 1];

        for(int i = 1 ; i <= n ; i++){
            long long v;
            int l,r;
            cin >> v >> l >> r;
            nodes[i].val = v;
            nodes[i].lchild = (l == 0 ? nullptr : &nodes[l]);
            nodes[i].rchild = (r == 0 ? nullptr : &nodes[r]);
        }

        if(isValidBST(&nodes[root])){
            cout << "true\n";
        }else{
            cout << "false\n";
        }
    }

    return 0;
}