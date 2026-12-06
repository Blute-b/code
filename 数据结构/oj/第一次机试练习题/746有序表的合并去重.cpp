/*

问题描述 
已知两个有序线性表L1和L2，每个线性表中数据元素的值为单调增的正整数（<100个），
各线性表内部无重复元素。把L2中的元素合并到L1中，要求L1中数据元素的值仍为单调递增，
且无重复元素。

问题输入 
第一行输入两个正整数a,b，分别表示第一个线性表L1和第二个线性表L2的长度；
第2行依次输入L1中单调增的a个正整数；第3行依次输入L2中单调增的b个正整数。
正整数均小于10000。

问题输出 
共有1行，最终合并并去重后的结果，每个数字之间有一个空格。

输入样例 
6 7
1 2 5 6 10 13
1 3 5 8 19 22 31

输出样例 
1 2 3 5 6 8 10 13 19 22 31
*/

#include <iostream>
using namespace std;

struct Node{
    int data;
    Node *next;
};

int main()
{
    int a,b;
    cin >> a >> b;

    Node *head1 = new Node;
    head1->next = NULL;

    Node *tail1 = head1;

    for(int i = 0 ; i < a ; i++){
        Node *s = new Node;

        cin >> s->data;
        s->next = NULL;

        tail1->next = s;
        tail1 = s;
    }

    Node *head2 = new Node;
    head2->next = NULL;

    Node *tail2 = head2;
    for(int i = 0 ; i < b ; i++){
        Node *s = new Node;
        cin >> s->data;
        s->next = NULL;

        tail2->next = s;
        tail2 = s;
    }

    Node *p = head1->next;
    Node *q = head2->next;

    Node *tail = head1;

    while(p != NULL && q != NULL){
        if(p->data < q->data){
            tail->next = p;
            tail = p;
            p = p->next;
        }else if(p->data > q->data){
            tail->next = q;
            tail = q;
            q = q->next;
        }else{
            tail->next = p;
            tail = p;
            p = p->next;

            Node *temp = q;
            q = q->next;
            delete temp;
        }
    }

    if(p != NULL){
        tail->next = p;
    }

    if(q != NULL){
        tail->next = q;
    }

    delete head2;

    p = head1->next;

    while(p != NULL){
        cout << p->data;

        if(p->next != NULL){
            cout << " ";
        }

        p = p->next;
    }

    cout << endl;

    p = head1;

    while(p != NULL){
        Node *temp = p;
        p = p->next;
        delete temp;
    }

    return 0;
}