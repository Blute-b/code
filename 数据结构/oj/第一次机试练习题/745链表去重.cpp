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
#include <cstdlib>
using namespace std;

struct Node{
    int address;
    int key;
    int nextAddress;
    Node *next;
};

int main()
{
    int firstAddress,n;
    cin >> firstAddress >> n;

    Node *data = new Node[100000];

    for(int i = 0 ; i < n ; i++){
        int address,key,nextAddress;
        cin >> address >> key >> nextAddress;

        data[address].address = address;
        data[address].key = key;
        data[address].nextAddress = nextAddress;
    }

    Node *head = new Node;
    head->next = NULL;

    Node *tail = head;

    int address = firstAddress;

    while(address != -1){
        Node *s = new Node;
        
        s->address = data[address].address;
        s->key = data[address].key;
        s->nextAddress = data[address].nextAddress;
        s->next = NULL;

        tail->next = s;
        tail = s;

        address = data[address].nextAddress;
    }

    delete[] data;

    bool appeared[10001] = {false};

    Node *pre = head;
    Node *p = head->next;
    int count = 0;

    while(p != NULL){
        int value = abs(p->key);

        if(appeared[value] == false){
            appeared[value] = true;
            count++;

            pre = p;
            p = p->next;
        }else{
            pre->next = p->next;

            Node *temp = p;
            p = p->next;

            delete temp;
        }
    }

    cout << count << endl;

    p = head->next;

    while(p != NULL){
        if(p->address < 10000) cout << 0;
        if(p->address < 1000) cout << 0;
        if(p->address < 100) cout << 0;
        if(p->address < 10) cout << 0;

        cout << p->address << " " << p->key << " ";

        if(p->next == NULL){
            cout << -1;
        }else{
            int nextAddress = p->next->address;

            if (nextAddress < 10000) cout << 0;
            if (nextAddress < 1000) cout << 0;
            if (nextAddress < 100) cout << 0;
            if (nextAddress < 10) cout << 0;

            cout << nextAddress;
        }
        cout << endl;
        p = p->next;
    }

    p = head;

    while(p != NULL){
        Node *temp = p;
         p = p->next;
         delete temp;
    }


    return 0;
}