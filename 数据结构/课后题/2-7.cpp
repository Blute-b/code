/*
设计一个算法，将链表中所有节点的链接方向原地逆转，即要求仅用原表的存储空间
*/

#include <iostream>
using namespace std;

struct Node{
    int a;
    Node *next;
};

Node* reverseList(Node *head){
    if(head == NULL || head->next == NULL){
        return head;
    }

    Node *p = head->next;
    head->next = NULL;

    while(p != NULL){
        Node *q = p->next;
        p->next = head->next;
        head->next = p;
        p = q;
    }

    return head;
}