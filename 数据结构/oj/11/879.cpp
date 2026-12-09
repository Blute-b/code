#include <iostream>
using namespace std;

const int INF = 10000;
int D[100][100];
int path[100][100];

void printPath(int u,int v){
    if(u == v){
        cout << u;
        return;
    }

    printPath(v,path[u][v]);
    cout << " " << v;
}

int main()
{
    int n;
    cin >> n;

    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < n ; j++){
            cin >> D[i][j];

            if(D[i][j] < INF && i != j){
                path[i][j] = i;
            }else{
                path[i][j] = -1;
            }
        }
    }

    for(int k = 0 ; k < n ; k++){
        for(int i = 0 ; i < n ; i++){
            for(int j = 0 ; j < n ; j++){
                if(D[i][k] + D[k][j] < D[i][j]){
                    D[i][j] = D[i][k] + D[k][j];
                    path[i][j] = path[k][j];
                }
            }
        }
    }

    int u,v;
    while(cin >> u >> v && !(u == -1 && v == -1)){
        if(D[u][v] >= INF){
            cout << "NO" << endl;
        }else{
            cout << D[u][v] << endl;
            printPath(u,v);
            cout << endl;
        }
    }

    return 0;
}