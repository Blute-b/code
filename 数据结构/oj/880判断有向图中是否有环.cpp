/*
问题描述
判断有向图中是否有环。
输入格式
	输入数据第一行是一个正整数，表示n个有向图，其余数据分成n组，
    每组第一个为一个整数，表示图中的顶点个数n，顶点数不超过100，
    之后为有向图的邻接矩阵。
输出格式
输出结果为一行，如果有环，则输出1，如果无环，则输出0。
按顺序输出这n个有向图的判断结果，前后结果的输出不加空格。
样例输入
3
2
0 1
0 0
3
0 1 1
0 0 0
0 0 0
4
0 1 0 0
0 0 0 1
0 0 0 1
1 0 0 0
样例输出
001

*/

/*
1.将所有入度为 0 的顶点入队。
2.每次取出一个顶点，删除它发出的边，让相邻顶点的入度减一。
3.如果某个顶点的入度变为 0，就将它入队。
4.最后，处理的顶点数等于顶点总数，说明无环；否则有环。
*/

#include <iostream>
#include <queue>
using namespace std;

bool hasCycle(int a[101][101],int n){
    int indegree[101] = {0};

    for(int i = 1 ; i <= n ; i++){
        for(int j = 1 ; j <= n ; j++){
            if(a[i][j] != 0){
                indegree[j]++;
            }
        }
    }

    queue<int> q;

    for(int i = 1 ; i <= n ; i++){
        if(indegree[i] == 0){
            q.push(i);
        }
    }

    int count = 0;

    while(!q.empty()){
        int u = q.front();
        q.pop();
        count++;

        for(int v = 1 ; v <= n ; v++){
            if(a[u][v] != 0){
                indegree[v]--;

                if(indegree[v] == 0){
                    q.push(v);
                }
            }
        }
    }

    return count != n;
}

int main()
{
    int t;
    cin >> t;

    for(int k = 0 ; k < t ; k++){
        int n;
        cin >> n;

        int a[101][101];

        for(int i = 1 ; i <= n ; i++){
            for(int j = 1 ; j <= n ; j++){
                cin >> a[i][j];
            }
        }

        if(hasCycle(a,n)){
            cout << 1;
        }else{
            cout << 0;
        }
    }

    cout << endl;
    return 0;
}