/*
内存限制
10000 Kb 
问题描述：
	用克鲁斯卡尔（Kruskal）算法求无向网的最小生成树。
输入：
	输入数据第一行为两个正整数n（1<n<=30）和m（1<m<100），
    分别表示顶点数和边数。后面紧跟m行数据，每行数据是一条边的信息，
    包括三个数字，分别表示该边的两个顶点和边上的权值。
输出：
	按顺序输出Kruskal算法求得的最小生成树的边集，每行一条边，
    包括三个数字，分别是该边的两个顶点和边上的权值，
    其中第一个顶点的编号应小于第二个顶点的编号。
示例输入
8 11
1 2 3
1 4 5
1 6 18
2 4 7
2 5 6
3 5 10
3 8 20
4 6 15
4 7 11
5 7 8
5 8 12
示例输出
1 2 3
1 4 5
2 5 6
5 7 8
3 5 10
5 8 12
4 6 15

*/

#include <iostream>
using namespace std;

struct edge{
    int head;
    int tail;
    int lowcost;
};

int main()
{
    int n,m;
    cin >> n >> m;

    edge Edge[100];
    int Vexset[31];

    for(int i = 0 ; i < m ; i++){
        cin >> Edge[i].head >> Edge[i].tail >> Edge[i].lowcost;

        if(Edge[i].head > Edge[i].tail){
            int temp = Edge[i].head;
            Edge[i].head = Edge[i].tail;
            Edge[i].tail = temp;
        }
    }

    for(int i = 0 ; i < m - 1 ; i++){
        for(int j = 0 ; j < m - 1 - i ; j++){
            if(Edge[j].lowcost > Edge[j + 1].lowcost){
                edge temp = Edge[j];
                Edge[j] = Edge[j + 1];
                Edge[j + 1] = temp;
            }
        }
    }

    for(int i = 0 ; i <= n ; i++){
        Vexset[i] = i;
    }

    int count = 0;

    for(int i = 0 ; i < m ; i++){
        int v1 = Edge[i].head;
        int v2 = Edge[i].tail;

        int vs1 = Vexset[v1];
        int vs2 = Vexset[v2];

        if(vs1 != vs2){
            cout << Edge[i].head << " " << Edge[i].tail << " " << Edge[i].lowcost << endl;

            for(int j = 0 ; j <= n ; j++){
                if(Vexset[j] == vs2){
                    Vexset[j] = vs1;
                }
            }

            count++;
            if(count == n - 1){
                break;
            }
        }
    }

    return 0;
}