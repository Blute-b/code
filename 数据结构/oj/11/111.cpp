#include <stdio.h>

#define MAXN 105

typedef struct Node{
    int x,y;
    int dir;
}Node;

int maze[MAXN][MAXN];
int vis[MAXN][MAXN];
Node path[MAXN * MAXN];

int dx[5] = {0,0,1,0,-1};
int dy[5] = {0,1,0,-1,0};

int main()
{
    int m,n;
    scanf("%d %d",&m,&n);

    int sx,sy,ex,ey;
    scanf("%d %d",&sx,&sy);
    scanf("%d %d",&ex,&ey);

    for(int i = 1 ; i <= m ; i++){
        for(int j = 1 ; j <= n ; j++){
            scanf("%d",&maze[i][j]);
        }
    }

    
}