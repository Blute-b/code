/*
数据由 3 行构成，第 1 行为 3 个正整数 n，m，t， n 表示第一个多项式的项数，m 表示第
二个多项式的项数，t 表示运算类型，0 为加法，1 为减法，每组数据的第 2 行包含 2n 个整
数，每两个整数分别表示第一个多项式每一项的系数和指数；第 3 行包含 2m 个整数，每两
个整数分别表示第二个多项式每一项的系数和指数。输入每一项按指数从低到高的顺序排
列。
问题输出
在一行上以多项式形式输出结果，指数按从低到高的顺序
输入样例
6 3 0
1 0 1 1 -3 2 1 3 1 4 1 5
-1 3 -2 4 1 5
输出样例
1+x-3x^2-x^4+2x^5
*/

#include <iostream>
using namespace std;

struct Node {
    int coef;
    int exp;
    Node *next;
};

// 在链表尾部追加一个新节点
void appendNode(Node*& tail, int coef, int exp) {
    Node *s = new Node;
    s->coef = coef;
    s->exp = exp;
    s->next = NULL;
    tail->next = s;
    tail = s;
}

Node* createPoly(int n) {
    Node *head = new Node;
    head->next = NULL;
    Node *tail = head;

    for (int i = 0; i < n; i++) {
        int c, e;
        cin >> c >> e;
        if (c == 0) continue;
        appendNode(tail, c, e);
    }

    return head;
}

Node* addPoly(Node *pa, Node *pb, int t) {
    Node *head = new Node;
    head->next = NULL;
    Node *tail = head;

    Node *p = pa->next;
    Node *q = pb->next;

    while (p != NULL && q != NULL) {
        if (p->exp < q->exp) {
            appendNode(tail, p->coef, p->exp);
            p = p->next;
        } else if (p->exp > q->exp) {
            int coef = (t == 1 ? -q->coef : q->coef);
            appendNode(tail, coef, q->exp);
            q = q->next;
        } else {
            int sum = p->coef + (t == 1 ? -q->coef : q->coef);
            if (sum != 0) {
                appendNode(tail, sum, p->exp);
            }
            p = p->next;
            q = q->next;
        }
    }

    while (p != NULL) {
        appendNode(tail, p->coef, p->exp);
        p = p->next;
    }

    while (q != NULL) {
        int coef = (t == 1 ? -q->coef : q->coef);
        appendNode(tail, coef, q->exp);
        q = q->next;
    }

    return head;
}

void printPoly(Node *head) {
    Node *p = head->next;
    if (p == NULL) {
        cout << "0" << endl;
        return;
    }

    bool first = true;
    while (p != NULL) {
        int c = p->coef;
        int e = p->exp;

        if (c > 0) {
            if (!first) cout << "+";
        } else {
            cout << "-";
            c = -c;
        }

        if (e == 0) {
            cout << c;
        } else if (e == 1) {
            if (c != 1) cout << c;
            cout << "x";
        } else {
            if (c != 1) cout << c;
            cout << "x^" << e;
        }

        first = false;
        p = p->next;
    }

    cout << endl;
}

int main() {
    int n, m, t;
    cin >> n >> m >> t;

    Node *pa = createPoly(n);
    Node *pb = createPoly(m);
    Node *result = addPoly(pa, pb, t);

    printPoly(result);
    return 0;
}