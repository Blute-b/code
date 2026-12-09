#include <iostream>
#include<stack>
using namespace std;

int main()
{
    int n;
    cin >> n;

    int arcs[105][105] = {0};
    int indegree[105] = {0};
    int ve[105] = {0};

    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < n ; j++){
            cin >> arcs[i][j];
            if(arcs[i][j] > 0){
                indegree[j]++;
            }
        }
    }

    stack<int> s;
    for(int i = 0 ; i < n ; i++){
        if(indegree[i] == 0){
            s.push(i);
        }
    }

    int m = 0;

    while(!s.empty()){
        int u = s.top();
        s.pop();
        m++;

        for(int v = 0 ; v < n ; v++){
            if(arcs[u][v] > 0){
                if(ve[u] + arcs[u][v] > ve[v]){
                    ve[v] = ve[u] + arcs[u][v];
                }

                indegree[v]--;
                if(indegree[v] == 0){
                    s.push(v);
                }
            }
        }
    }

    if(m < n){
        cout << "NO" << endl;
    }else{
        cout << ve[n - 1] << endl;
    }

    return 0;
}