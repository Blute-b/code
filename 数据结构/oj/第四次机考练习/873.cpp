#include <iostream>
#include <queue>
using namespace std;

const int MAXN = 1005;
int a[MAXN][MAXN] = {0};
bool visited[MAXN] = {false};

int main()
{
    int n,m;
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
        if(visited[i]) continue;

        q.push(i);
        visited[i] = true;

        while(!q.empty()){
            int v = q.front();
            q.pop();

            for(int j = 1 ; j <= n ; j++){
                if(a[v][j] == 1 && !visited[j]){
                    q.push(j);
                    visited[j] = true;
                }
            }
        }
        total++;
    }

    cout << total - 1 << endl;
    return 0;
}