/*
问题描述
建立二叉链表，统计二叉树中的叶子结点数并输出。

输入说明
按照完全二叉树的形式输入二叉树的各结点数据(字符)，
其中虚结点用'@'表示。输入以'#'结束。

输出说明
输出叶子结点的个数及具体值。第一行为叶子结点的数据值，
各数据用空格分隔，第二行为叶子结点的个数。

输入样例
abc@@de#

输出样例
b d e
3

*/
#include <iostream>
#include <string>
#include <stack>
using namespace std;

struct Node{
    char data;
    Node* left;
    Node* right;
};

int main()
{
    string s;
    char ch;

    while(cin >> ch){
        if(ch == '#'){
            break;
        }
        s += ch;
    }

    int n = s.size();
    Node* nodes = new Node[n];

    for(int i = 0 ; i < n ; i++){
        nodes[i].data = s[i];
        nodes[i].left = NULL;
        nodes[i].right = NULL;
    }

    for(int i = 0 ; i < n ; i++){
        if(s[i] == '@'){
            continue;
        }

        int l = 2 * i + 1;
        int r = 2 * i + 2;

        if(l < n && s[l] != '@'){
            nodes[i].left = &nodes[l];
        }

        if(r < n && s[r] != '@'){
            nodes[i].right = &nodes[r];
        }
    }

    stack<Node*> st;
    int count = 0;

    st.push(&nodes[0]);

    while(!st.empty()){
        Node* p = st.top();
        st.pop();

        if(p->left == NULL && p->right == NULL){
            if(count > 0){
                cout << " ";
            }

            cout << p->data;
            count ++;
        }

        if(p->right != NULL){
            st.push(p->right);
        }

        if(p->left != NULL){
            st.push(p->left);
        }
    }

    cout << endl;
    cout << count << endl;

    delete[] nodes;

    return 0;
}