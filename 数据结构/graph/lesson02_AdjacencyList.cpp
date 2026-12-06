#include <iostream>
using namespace std;

const int MVNum = 100;  //最大顶点数

// 一个边结点：记录邻接顶点的下标、边权、下一个边结点。
struct ArcNode {        //边结点
    int adjvex;         //该边所指向的顶点的位置
    int info;           //和边有关的信息
    ArcNode* nextarc;   //指向下一条边的指针
};

// 一个顶点的表头。
struct VNode {
    char data;           //顶点信息
    ArcNode* firstarc;   //指向第一条依附该顶点的边的指针
};

struct ALGraph {
    VNode vertices[MVNum];
    int vexnum, arcnum;
};

int main() {
    ALGraph g{};
    g.vexnum = 6;
    // 本节只手动连接 V1 的链，不是整张无向图的完整邻接表。
    // arcnum 暂不填写，完成全部链后再统计整图边数。
    for (int i = 0; i < g.vexnum; ++i) {
        g.vertices[i].data = '1' + i;
        g.vertices[i].firstarc = nullptr;
    }

    // 同一张图中 V1 的邻接点：V2(8)、V4(7)、V5(4)、V6(9)。
    // 注意存的是数组下标 1、3、4、5，不是顶点编号 2、4、5、6。
    ArcNode a{1, 8, nullptr};
    ArcNode b{3, 7, nullptr};
    ArcNode c{4, 4, nullptr};
    ArcNode d{5, 9, nullptr};

    g.vertices[0].firstarc = &a;
    a.nextarc = &b;
    b.nextarc = &c;
    c.nextarc = &d;
    // d.nextarc 保持 nullptr，表示链表结束。

    // 从表头出发，沿 nextarc 依次访问。
    ArcNode* p = g.vertices[0].firstarc;
    int degree = 0;
    cout << "V1 neighbors:\n";
    while (p != nullptr) {
        cout << "V" << g.vertices[p->adjvex].data
             << " weight: " << p->info << '\n';
        degree++;
        p = p->nextarc;
    }
    cout << "Degree of V1: " << degree << '\n';

    // 练习：第一个边结点 a 的 adjvex 为什么是 1，而不是 2？
    // 局部结点 a、b、c、d 在 main 结束前始终有效，无需 new/delete。
}
