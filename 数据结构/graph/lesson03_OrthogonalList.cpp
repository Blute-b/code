#include <iostream>
using namespace std;

const int MVNum = 100;

// 一条有向边（弧）只有一个结点，但同时参加两条链。
struct ArcBox {
    int tailvex;       // 弧尾（起点）的数组下标
    int headvex;       // 弧头（终点）的数组下标
    ArcBox* hlink;     // 下一条终点相同的弧：沿入边链走
    ArcBox* tlink;     // 下一条起点相同的弧：沿出边链走
    int id;            // 图片中的 e 编号，仅用于显示
};

struct VexNode {
    char data;
    ArcBox* firstin;   // 第一条指向自己的弧
    ArcBox* firstout;  // 第一条从自己出发的弧
};

struct OLGraph {
    VexNode vertices[MVNum];
    int vexnum, arcnum;
};

void printArc(const OLGraph& g, const ArcBox* p) {
    cout << "e" << p->id << "(V" << g.vertices[p->tailvex].data
         << "->V" << g.vertices[p->headvex].data << ") ";
}

int printOut(const OLGraph& g, int i) {
    int degree = 0;
    ArcBox* p = g.vertices[i].firstout;
    while (p != nullptr) {
        printArc(g, p);
        degree++;
        p = p->tlink; // 出边链：起点相同，用 tlink。
    }
    return degree;
}

int printIn(const OLGraph& g, int i) {
    int degree = 0;
    ArcBox* p = g.vertices[i].firstin;
    while (p != nullptr) {
        printArc(g, p);
        degree++;
        p = p->hlink; // 入边链：终点相同，用 hlink。
    }
    return degree;
}

int main() {
    OLGraph g{};
    g.vexnum = 4;
    g.arcnum = 7;
    for (int i = 0; i < g.vexnum; ++i) {
        g.vertices[i].data = '1' + i;
        // g{} 已把 firstin、firstout 初始化为空指针。
    }

    // 按截图建边。V1~V4 的数组下标分别是 0~3。
    // 字段顺序：tailvex, headvex, hlink, tlink, id。
    ArcBox e1{0, 1, nullptr, nullptr, 1}; // V1 -> V2
    ArcBox e2{0, 2, nullptr, nullptr, 2}; // V1 -> V3
    ArcBox e3{2, 0, nullptr, nullptr, 3}; // V3 -> V1
    ArcBox e4{2, 3, nullptr, nullptr, 4}; // V3 -> V4
    ArcBox e5{3, 0, nullptr, nullptr, 5}; // V4 -> V1
    ArcBox e6{3, 1, nullptr, nullptr, 6}; // V4 -> V2
    ArcBox e7{3, 2, nullptr, nullptr, 7}; // V4 -> V3

    // 第一步：按起点串出边链，只设置 firstout 和 tlink。
    g.vertices[0].firstout = &e1;
    e1.tlink = &e2;
    // V2 没有出边，firstout 保持 nullptr。
    g.vertices[2].firstout = &e3;
    e3.tlink = &e4;
    g.vertices[3].firstout = &e5;
    e5.tlink = &e6;
    e6.tlink = &e7;

    // 第二步：同一批结点按终点串入边链，只设置 firstin 和 hlink。
    g.vertices[0].firstin = &e3;
    e3.hlink = &e5;
    g.vertices[1].firstin = &e1;
    e1.hlink = &e6;
    g.vertices[2].firstin = &e2;
    e2.hlink = &e7;
    g.vertices[3].firstin = &e4;

    // 每条链末尾的指针保持 nullptr。
    // 没有复制边结点：例如出边链和入边链中的 e1 是同一个变量。
    int totalOut = 0, totalIn = 0;
    for (int i = 0; i < g.vexnum; ++i) {
        cout << "V" << g.vertices[i].data << " out: ";
        int outDegree = printOut(g, i);
        cout << " | degree = " << outDegree << '\n';
        cout << "V" << g.vertices[i].data << " in : ";
        int inDegree = printIn(g, i);
        cout << " | degree = " << inDegree << "\n\n";
        totalOut += outDegree;
        totalIn += inDegree;
    }
    cout << "Total out = " << totalOut << ", total in = " << totalIn
         << ", arcs = " << g.arcnum << '\n';

    // e1~e7 是 main 的局部变量，在上述遍历期间都有效，无需 delete。
}
