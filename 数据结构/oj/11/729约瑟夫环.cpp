/*
问题描述  
编号为1,2,...,n 的 n 个人按顺时针方向围坐一圈，
每人持有一个密码（正整数）。现在给定一个随机数m>0，从编号
为1的人开始，按顺时针方向1开始顺序报数，报到m时停止。报m
的人出圈，同时留下他的密码作为新的m值，从他在顺时针方向上的
下一个人开始，重新从1开始报数，如此下去，直至所有的人全部
出圈为止。试设计程序求解出列顺序。 
问题输入  
输入数据第一行为两个正整数n和m，分别表示人的个数及初始
随机数，每组数据的第二行为n个整数，表示每个人持有的密码。  
问题输出  
用一行输出n个整数表示依次出圈人的编号，整数之间用空格分隔。 
输入样例  
7 20 
3 1 7 2 4 8 4  
输出样例  
6 1 4 7 2 3 5  
提示  
使用不带头节点的循环链表。
*/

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