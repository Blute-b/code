/*
问题描述  
求无向图连通子图个数。 
问题输入  
测试数据由m+1行构成，第一行为两个正整数n（1<n<=30）和m（1<m<100），分别表示
顶点数（顶点编号为1,2,…,n）和边数，其后是m行数据，每行数据是一条边的信息，包括
两个数字，分别表示该边关联的两个顶点。  
问题输出  
输出两行信息，第一行输出该图中连通子图的个数。第二行按照升序输出每个连通子图中顶
点个数。  
输入样例  
9 8 
1 2 
1 3 
2 4 
3 4 
5 7 
5 6 
6 7 
8 9 
  
输出样例  
3 
2 3 4
*/

#include <iostream>
#include <queue>
using namespace std;

int main()
{
    int n,m;

    int a[31][31] = {0};
    bool visited[31] = {false};
    int num[31] = {0};

    cin >> n >> m;

    for(int i = 0 ; i < m ; i++){
        
        int u,v;
        cin >> u >> v;

        a[u][v] = 1;
        a[v][u] = 1;
    }

    queue<int> q;
    int total = 0;

    for(int i = 1 ; i <= n ; i++){
        if(visited[i]){
            continue;
        }

        int cnt = 0;
        q.push(i);
        visited[i] = true;

        while(!q.empty()){
            int v = q.front();
            q.pop();
            cnt++;

            for(int j = 1 ; j <= n ; j++){
                if(a[v][j] == 1 && !visited[j]){
                    q.push(j);
                    visited[j] = true;
                }
            }
        }

        num[total] = cnt;
        total++;
    }

    for(int i = 0 ; i < total - 1 ; i++){
        for(int j = 0 ; j < total - 1 - i ; j++){
            if(num[j] > num[j + 1]){
                int temp = num[j];
                num[j] = num[j + 1];
                num[j + 1] = temp;
            }
        }
    }

    cout << total <<  endl;

    for(int i = 0 ; i < total ; i++){
        if(i > 0){
            cout << " ";
        }
        cout << num[i];
    }
    cout << endl;
    return 0;
}