/*
设计一个算法，删除递增有序链表中值大于mink且小于maxk的所有元素
*/

#include <iostream>
using namespace std;

struct Node{
    int a;
    Node *next;
};

Node* createPoly(int n){
    Node *head = new Node;
    head->next = NULL;
    Node *tail = head;

    cout << "请输入 " << n << " 个递增有序的整数: ";
    for(int i = 0 ; i < n ; i++){
        int num;
        cin >> num;

        Node *s = new Node;
        s->a = num;
        tail->next = s;
        tail = s;
    }
    tail->next = NULL;
    return head;
}

int main()
{
    int n,mink,maxk;

    cout << "请输入链表节点个数 n: ";
    if(!(cin >> n)) return 0;

    Node *head = createPoly(n);

    cout << "请输入mink和maxk: ";
    cin >> mink >> maxk;

    Node *p = head;
    while(p->next != NULL && p->next->a <= mink){
        p = p->next;
    }

    while(p->next != NULL && p->next->a < maxk){
        Node *temp = p->next;
        p->next = temp->next;
        delete temp;
    }

    cout << "删除后的链表元素为: ";
    Node *q = head->next;
    while(q != NULL){
        cout << q->a << " ";
        q = q->next;
    }
    cout << endl;

    return 0;
}