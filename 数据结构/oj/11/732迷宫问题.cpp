/*
问题描述 
以一个m*n的长方阵表示迷宫，0和1分别表示迷宫的通路和障碍。
设计一个程序，对任意设定的迷宫，求出一条从入口到出口的通路，
或得出没有通路的结论。
问题输入 
一组数据，输入数据第1行为两个正整数m和n，m表示迷宫高度，
n表示迷宫宽度，m<100,n<100；
第2行为两个整数，分表表示起点的行列位置；第3为两个整数，
分别表示终点的行列位置；
其后为m行数据，每行n个整数，表示迷宫对应位置的状态，
0表示通路，1表示障碍。 
问题输出 
以三元组(i,j,d)形式输出从起点到终点搜索到的第一条通路，
没有则输出no。
其中三元组中的(i,j)表示迷宫中的一个坐标，
d表示走到下一坐标的方向，d=1表示向右走，d=2为向下走，
d=3为向左走，d=4为向上走。
输入样例 
8 8
1 1
8 8
0 0 1 0 0 0 1 0
0 0 1 1 0 0 1 0
0 0 0 0 1 1 0 0
0 1 1 1 0 0 0 0
0 0 0 1 1 0 0 0
0 1 0 0 0 1 0 0
0 1 1 1 0 1 1 0
1 1 0 0 0 0 0 0
 
输出样例 
(1,1,1),(1,2,2),(2,2,2),(3,2,3),(3,1,2),(4,1,2),(5,1,1),(5,2,1),(5,3,2),(6,3,1),(6,4,1),(6,5,2),(7,5,2),(8,5,1),(8,6,1),(8,7,1),(8,8,1) 

*/

#include <stdio.h>

#define MAXN 105

struct Node {
    int x, y;
    int dir;
};

int maze[MAXN][MAXN];
int vis[MAXN][MAXN];
struct Node path[MAXN * MAXN];

int dx[5] = {0, 0, 1, 0, -1};
int dy[5] = {0, 1, 0, -1, 0};

int main(void) {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;

    int sx, sy, ex, ey;
    scanf("%d %d", &sx, &sy);
    scanf("%d %d", &ex, &ey);

    int i, j;
    for (i = 1; i <= m; i++) {
        for (j = 1; j <= n; j++) {
            scanf("%d", &maze[i][j]);
        }
    }

    if (sx < 1 || sx > m || sy < 1 || sy > n ||
        ex < 1 || ex > m || ey < 1 || ey > n ||
        maze[sx][sy] == 1 || maze[ex][ey] == 1) {
        printf("no\n");
        return 0;
    }

    int top = 0;
    path[top].x = sx;
    path[top].y = sy;
    path[top].dir = 0;
    vis[sx][sy] = 1;

    int found = 0;

    while (top >= 0) {
        int x = path[top].x;
        int y = path[top].y;

        if (x == ex && y == ey) {
            found = 1;
            break;
        }

        int moved = 0;

        while (path[top].dir < 4) {
            path[top].dir++;
            int d = path[top].dir;

            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx >= 1 && nx <= m && ny >= 1 && ny <= n &&
                maze[nx][ny] == 0 && !vis[nx][ny]) {
                vis[nx][ny] = 1;
                top++;
                path[top].x = nx;
                path[top].y = ny;
                path[top].dir = 0;
                moved = 1;
                break;
            }
        }

        if (!moved) {
            top--;
        }
    }

    if (!found) {
        printf("no\n");
        return 0;
    }

    for (i = 0; i <= top; i++) {
        int x = path[i].x;
        int y = path[i].y;
        int d;

        if (i == top) {
            d = 1;
        } else {
            int nx = path[i + 1].x;
            int ny = path[i + 1].y;

            if (ny == y + 1)      d = 1;
            else if (nx == x + 1) d = 2;
            else if (ny == y - 1) d = 3;
            else                  d = 4;
        }

        printf("(%d,%d,%d)", x, y, d);
        if (i != top) printf(",");
    }
    printf("\n");

    return 0;
}