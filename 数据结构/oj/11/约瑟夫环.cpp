#include <iostream>
using namespace std;

struct Node{
    int id;
    long long pwd;
    Node *next;
};

int main()
{
    int n;
    long long m;
    cin >> n >> m;

    Node *head = NULL;
    Node *tail = NULL;


    for(int i = 1 ; i <= n ; i++){
        long long pwd;
        cin >> pwd;

        Node *s = new Node;
        s->id = i;
        s->pwd = pwd;
        s->next = NULL;

        if(head == NULL){
            head = s;
            tail = s;
        }else{
            tail->next = s;
            tail = s;
        }
    }

    tail->next = head;

    Node *pre = tail;
    Node *p = head;
    int count = n;

    while(p->next != p){
        int steps = (int)((m - 1) % count);

        for(int i = 1 ; i <= steps ; i++){
            pre = p;
            p = p->next;
        }

        cout << p->id << " ";

        m = p->pwd;

        pre->next = p->next;

        Node *temp = p;
        if(p == head){
            head = p->next;
        }

        p = pre->next;

        delete temp;
        count--;
    }

    cout << p->id << endl;

    delete p;

    return 0;
}