#include <iostream>
using namespace std;

struct Node{
    int val;
    Node *next;
};

int main()
{
    int n,m;
    cin >> n >> m;
    
    Node *head = NULL;
    Node *tail = NULL;

    for(int i = 0 ; i < n ; i ++){
        int x;
        cin >> x;

        Node *s = new Node;
        s->val = x;
        s->next = NULL;

        if(head == NULL){
            head = s;
            tail = s;
        }else{
            tail->next = s;
            tail = s;
        }
    }

    Node *p = new Node;
    p->val = m;
    p->next = NULL;

    if(head == NULL || m <= head->val){
        p->next = head;
        head = p;
    }else{
        Node *pre = head;
        while(pre->next != NULL && pre->next->val < m){
            pre = pre->next;
        }
        p->next = pre->next;
        pre->next = p;
    }

    Node *cur = head;
    int first = 1;
    while(cur != NULL){
        if(!first){
            cout << " ";
        }
        cout << cur->val;
        first = 0;
        cur = cur->next;
    }
    cout << endl;

    while(head != NULL){
        Node *temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}