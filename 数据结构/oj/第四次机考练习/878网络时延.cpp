/*
问题描述 
    有N个网络节点，标记为1到N。
    给定一个二维数组times[M][3]，表示信号经过有向边的
    传递时间。times[i][3] = {u, v, w}, 其中u是源节点，
    v是目标节点，w是一个信号从源节点传递到目标节点的时间，
    即二维数组中的一行表示一条带权有向边。
    现在，我们向当前的节点K 发送一个信号。最少需要多长时
    间才能使所有节点都收到信号？如果不能使所有节点收到信号，
    返回-1。
注意：
    1、	M的范围在[1,50]之间
    2、	N的范围在[1, 20] 之间。
    3、	K的范围在[1, N] 之间。
    4、	所有的边times[i][3] =（u, v, w）都有1 <= u, v <= N 且 1 <= w <= 50。
问题输入 
    多行输入数据，第1行为3个正整数，分别是M，N，K。
    接下来有M行，每行有3个正整数，分别是u, v, w。
问题输出 
	输出一个数，表示需要多久才能使所有节点都收到信号。
    如果不能使所有节点收到信号，返回-1
输入样例 
3 4 2
2 1 1
2 3 1
3 4 1
输出样例 
2
*/

#include <iostream>
using namespace std;

const int MAXINT = 1000000;

int main()
{
    int m,n,k;
    cin >> m >> n >> k;

    int arcs[21][21];
    for(int i = 1 ; i <= n ; i++){
        for(int j = 1 ; j <= n ; j++){
            if(i == j) arcs[i][j] = 0;
            else arcs[i][j] = MAXINT;
        }
    }

    bool s[21] = {false};

    for(int i = 1 ; i <= m ; i++){
        int u,v,w;
        cin >> u >> v >> w;

        arcs[u][v] = w;
    }
    
    int d[21];
    for(int i = 1 ; i <= n ; i++){
        d[i] = arcs[k][i];
    }
    
    s[k] = true;
    d[k] = 0;

    for(int i = 1 ; i < n ; i++){
        int minval = MAXINT;
        int v = -1;

        for(int w = 1 ; w <= n ; w++){
            if(!s[w] && d[w] < minval){
                v = w;minval = d[w];
            }
        }

        if(v == -1) break;

        s[v] = true;
        for(int w = 1 ; w <= n ; w++){
            if(!s[w] && (d[v] + arcs[v][w] < d[w])){
                d[w] = d[v] + arcs[v][w];
            }
        }
    }

    int ans = 0;
    for(int i = 1 ; i <= n ; i++){
        if(d[i] == MAXINT){
            cout << -1;
            return 0;
        }

        if(d[i] > ans){
            ans = d[i];
        }
    }

    cout << ans << endl;
    return 0;
}