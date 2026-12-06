#include <iostream>
#include <iomanip>
using namespace std;

const int MVNum = 100;
const int MaxInt = 32767; // Represents infinity (no edge) in this example.

struct AMGraph {
    char vexs[MVNum];  // 顶点表
    int arcs[MVNum][MVNum]; // 邻接矩阵
    int vexnum, arcnum;
};

// 求下标为 i 的顶点的度：扫描这一行，每找到一条边就加 1。
// 本课只讨论无自环的无向图，i 必须是有效下标。
int getDegree(const AMGraph& g, int i) {
    int degree = 0;
    for (int j = 0; j < g.vexnum; ++j) {
        if (g.arcs[i][j] != MaxInt) {
            degree++;
        }
    }
    return degree;
}

// 输出指定顶点的邻接点。
void printNeighbors(const AMGraph& g, int i) {
    for (int j = 0; j < g.vexnum; ++j) {
        if (g.arcs[i][j] != MaxInt) {
            cout << "V" << g.vexs[j] << " ";
        }
    }
    cout << '\n';
}

// 只扫描主对角线上方，避免把同一条无向边数两次。
int countEdges(const AMGraph& g) {
    int count = 0;
    for (int i = 0; i < g.vexnum; ++i) {
        for (int j = i + 1; j < g.vexnum; ++j) {
            if (g.arcs[i][j] != MaxInt) {
                count++;
            }
        }
    }
    return count;
}

// v 是顶点名称，例如 '4'；返回的 3 才是数组下标。
int LocateVex(const AMGraph& g, char v) {
    for (int i = 0; i < g.vexnum; ++i) {
        if (g.vexs[i] == v) {
            return i;  // 找到了，立即返回。
        }
    }
    return -1;  // 全部找过仍不存在，才能返回 -1。
}

// 新增边或修改已有边。成功返回 true，输入不合法返回 false。
bool setEdge(AMGraph& g, char v1, char v2, int weight) {
    int i = LocateVex(g, v1);
    int j = LocateVex(g, v2);
    // 先检查，不能使用 -1 访问数组。
    if (i == -1 || j == -1) {
        cout << "Vertex does not exist.\n";
        return false;
    }
    // 本课无自环；MaxInt 保留为无边标记，示例限定权值小于它。
    if (i == j || weight >= MaxInt) {
        cout << "No self-loops; weight must be less than 32767.\n";
        return false;
    }
    if (g.arcs[i][j] == MaxInt) {
        g.arcnum++;  // 只有新增边才增加边数；修改边权不增加。
    }
    g.arcs[i][j] = weight;
    g.arcs[j][i] = weight;
    return true;
}

int main() {
    AMGraph g{};
    g.vexnum = 6;
    g.arcnum = 11;

    // V1, V2, ..., V6 correspond to indices 0, 1, ..., 5.
    for (int i = 0; i < g.vexnum; ++i) {
        g.vexs[i] = '1' + i;
        for (int j = 0; j < g.vexnum; ++j)
            g.arcs[i][j] = MaxInt;
    }

    // Each undirected edge occupies two symmetric entries.
    g.arcs[0][1] = g.arcs[1][0] = 8; // V1--V2
    g.arcs[0][3] = g.arcs[3][0] = 7; // V1--V4
    g.arcs[0][4] = g.arcs[4][0] = 4; // V1--V5
    g.arcs[0][5] = g.arcs[5][0] = 9; // V1--V6
    g.arcs[1][2] = g.arcs[2][1] = 2; // V2--V3
    g.arcs[1][3] = g.arcs[3][1] = 1; // V2--V4
    g.arcs[2][3] = g.arcs[3][2] = 3; // V3--V4
    g.arcs[2][4] = g.arcs[4][2] = 2; // V3--V5
    g.arcs[2][5] = g.arcs[5][2] = 2; // V3--V6
    g.arcs[4][5] = g.arcs[5][4] = 6; // V5--V6

    // V4--V6
    g.arcs[3][5] = g.arcs[5][3] = 2;

    cout << setw(5) << "";
    for (int j = 0; j < g.vexnum; ++j)
        cout << setw(5) << g.vexs[j];
    cout << '\n';
    for (int i = 0; i < g.vexnum; ++i) {
        cout << setw(5) << g.vexs[i];
        for (int j = 0; j < g.vexnum; ++j) {
            if (g.arcs[i][j] == MaxInt)
                cout << setw(5) << "INF";
            else
                cout << setw(5) << g.arcs[i][j];
        }
        cout << '\n';
    }
    cout << "Vertices: " << g.vexnum << ", edges: " << g.arcnum << '\n';

    // 1. 各顶点的邻接点和度。
    int degreeSum = 0;
    for (int i = 0; i < g.vexnum; ++i) {
        cout << "V" << g.vexs[i] << " neighbors: ";
        printNeighbors(g, i);
        int degree = getDegree(g, i);
        cout << "Degree: " << degree << '\n';
        degreeSum += degree;
    }
    cout << "Degree sum: " << degreeSum << '\n';
    cout << "Edges (sum / 2): " << degreeSum / 2 << '\n';
    cout << "Edges (upper triangle): " << countEdges(g) << '\n';

    // 2. 顶点名称与下标。
    cout << "Locate V4: " << LocateVex(g, '4') << '\n';
    cout << "Locate V9: " << LocateVex(g, '9') << '\n';

    // 3. 输入一条边，例如 3 6 2。输入 0 则跳过。
    cout << "Enter v1 v2 weight (e.g. 3 6 2), or 0 to skip: ";
    char v1, v2;
    int weight;
    if (!(cin >> v1) || v1 == '0') {
        return 0;
    }
    if (!(cin >> v2 >> weight)) {
        cout << "Invalid input.\n";
        return 0;
    }
    if (setEdge(g, v1, v2, weight)) {
        int i = LocateVex(g, v1);
        int j = LocateVex(g, v2);
        cout << "arcs[" << i << "][" << j << "] = " << g.arcs[i][j] << '\n';
        cout << "arcs[" << j << "][" << i << "] = " << g.arcs[j][i] << '\n';
        cout << "Edges: " << g.arcnum << '\n';
    }
}


