/*
将两个递增的有序链表合并为一个递增的有序链表。
要求结果链表仍使用两个链表的存储空间，不另外占用其他的存储空间。表中不允许有重复的数据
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

Node* mergePoly(Node *pa, Node *pb){
    Node *p = pa->next;
    Node *q = pb->next;
    Node *pc = pa;
    
    while(p != NULL || q != NULL){
        Node *chosen = NULL;
        
        if(p != NULL && q != NULL){
            if(p->a < q->a){
                chosen = p;
                p = p->next;
            }
            else if(p->a > q->a){
                chosen = q;
                q = q->next;
            }
            else {
                chosen = p;
                p = p->next;
                
                Node *temp = q;
                q = q->next;
                delete temp;
            }
        }
        else if(p != NULL){
            chosen = p;
            p = p->next;
        }
        else { // q != NULL
            chosen = q;
            q = q->next;
        }
        
        if(pc != pa && chosen->a == pc->a){
            delete chosen;
        }
        else {
            pc->next = chosen;
            pc = chosen;
        }
    }
    
    pc->next = NULL;
    delete pb;
    return pa;
}

void printList(Node *head){
    Node *p = head->next;
    if(p == NULL) {
        cout << "空链表";
    }
    while(p != NULL){
        cout << p->a << " ";
        p = p->next;
    }
    cout << endl;
}

int main()
{
    int n, m;
    
    cout << "请输入第一个递增链表的元素个数: ";
    if (!(cin >> n)) return 0;
    cout << "请输入这 " << n << " 个元素: ";
    Node *pa = createPoly(n);
    
    cout << "请输入第二个递增链表的元素个数: ";
    cin >> m;
    cout << "请输入这 " << m << " 个元素: ";
    Node *pb = createPoly(m);
    
    cout << "合并前 链表1: ";
    printList(pa);
    cout << "合并前 链表2: ";
    printList(pb);
    
    Node *merged = mergePoly(pa, pb);
    
    cout << "合并后去重的递增链表: ";
    printList(merged);
    
    return 0;
}