/*
问题描述：
给定一个键值为整数的单链表 L，将键值的绝对值有重复的结点删除：即对任意键值 K，只
有键值或其绝对值等于 K 的第一个结点被保留在 L 中。例如，下面单链表 L 包含键值 21、
-15、15、7、-15，如下图（a）所示；去重后的链表 L 包含键值 21、-15、7，如下图（b）
所示。

输入说明：
输入的第一行包含两个整数，分别表示链表第一个结点的地址和结点个数 n（1≤n≤100）。结
点地址是一个非负的 5 位整数，NULL 指针用-1 表示。
随后 n 行，每行含 3 个整数，按下列格式给出一个结点的信息：
Address Key Next
其中 Address 是结点的地址，Key 是绝对值不超过 10000 的整数，Next 是下一个结点的地址。
输出说明：
输出的第一行为去重后链表 L 的长度，换行；接下来按顺序输出 L 的所有结点，每个结点
占一行，按照 Address Key Next 的格式输出，间隔 1 个空格。
测试样例：
输入样例 1
00100 5
99999 7 87654
23854 -15 00000
87654 -15 -1
00000 15 99999
00100 21 23854
输出样例 1
3
00100 21 23854
23854 -15 99999
99999 7 -1
*/

#include <iostream>
using namespace std;

struct Node{
    int addr;
    int key;
    int next_addr;
    Node* next;
};

Node* nodemap[100000] = {nullptr};
bool visited[10005] = {false};

int main()
{
    int head_addr,n;
    cin >> head_addr >> n;

    for(int i = 0 ; i < n ; i++){
        int addr,key,next_addr;
        cin >> addr >> key >> next_addr;

        Node *p = new Node;
        p->addr = addr;
        p->key = key;
        p->next_addr = next_addr;
        p->next = nullptr;

        nodemap[addr] = p;
    }

    Node* head = nodemap[head_addr];
    Node* curr = head;
    while(curr != nullptr){
        if(curr->next_addr != -1){
            curr->next = nodemap[curr->next_addr];
        }else{
            curr->next = nullptr;
        }
        curr = curr->next;
    }

    Node* prev = nullptr;
    curr = head;
    int len = 0;

    while(curr != nullptr){
        int abs_key = curr->key;
        if(abs_key < 0){
            abs_key = -abs_key;
        }

        if(visited[abs_key]){
            prev->next = curr->next;
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }else{
            visited[abs_key] = true;
            len++;
            prev = curr;
            curr = curr->next;
        }
    }

    cout << len << "\n";
    curr = head;
    while(curr != nullptr){
        if (curr->addr < 10) {
            cout << "0000";
        } else if (curr->addr < 100) {
            cout << "000";
        } else if (curr->addr < 1000) {
            cout << "00";
        } else if (curr->addr < 10000) {
            cout << "0";
        }
        cout << curr->addr << " " << curr->key << " ";
        if(curr->next == nullptr){
            cout << "-1\n";
        }else{
            int nextAddr = curr->next->addr;
            if (nextAddr < 10) {
                cout << "0000";
            } else if (nextAddr < 100) {
                cout << "000";
            } else if (nextAddr < 1000) {
                cout << "00";
            } else if (nextAddr < 10000) {
                cout << "0";
            }
            cout << nextAddr << "\n";
        }

        curr = curr->next;
    }

    curr = head;
    while(curr != nullptr){
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }

    return 0;
}