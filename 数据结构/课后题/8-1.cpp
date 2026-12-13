#include <iostream>
using namespace std;

struct LNode {
    int data;
    LNode *next;
};

void CreateList(LNode *&L, int n) {
    L = new LNode;
    L->next = NULL;
    LNode *r = L;
    for (int i = 0; i < n; ++i) {
        LNode *p = new LNode;
        cin >> p->data;
        p->next = NULL;
        r->next = p;
        r = p;
    }
}

void SelectSort(LNode *&L) {
    if (!L || !L->next) return;
    for (LNode *p = L->next; p->next != NULL; p = p->next) {
        LNode *minp = p;
        for (LNode *q = p->next; q != NULL; q = q->next) {
            if (q->data < minp->data) {
                minp = q;
            }
        }
        if (minp != p) {
            int temp = p->data;
            p->data = minp->data;
            minp->data = temp;
        }
    }
}

void PrintList(LNode *L) {
    for (LNode *p = L->next; p != NULL; p = p->next) {
        cout << p->data << (p->next ? " " : "\n");
    }
}

int main() {
    int n;
    cin >> n;
    LNode *L;
    CreateList(L, n);
    SelectSort(L);
    PrintList(L);
    return 0;
}