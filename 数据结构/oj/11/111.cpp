#include <iostream>
#include <stack>
using namespace std;

struct step{
    int row;
    int col;
    int dir;
};

int maze[101][100];
bool visited[100][100];

int main()
{
    int m,n;
    int startRow,startCol,endRow,endCol;

    cin >> m >> n;
    cin >> startRow >> startCol;
    cin >> endRow >> endCol;

    for(int i = 1 ; i <= m ; i++){
        for(int j = 1 ; j <= n ; j++){
            cin >> maze[i][j];
        }
    }

    int dr[5] = {0, 0, 1, 0, -1};
    int dc[5] = {0, 1, 0, -1, 0};

    stack<step> st;
    st.push({startRow,startCol,1});
    visited[startRow][startCol] = true;

    bool found = false;

    while(!st.empty()){
        step cur = st.top();

        if(cur.row == endRow && cur.col == endCol){
            found = true;
            break;
        }

        if(cur.dir > 4){
            st.pop();
            if(!st.empty()){
                st.top().dir++;
            }
            continue;
        }

        int nextRow = cur.row + dr[cur.dir];
        int nextCol = cur.col + dc[cur.dir];

        if(nextRow >= 1 && nextRow <= m &&
            nextCol >= 1 && nextCol <= n &&
            maze[nextRow][nextCol] == 0 &&
            !visited[nextRow][nextCol]){
                visited[nextRow][nextCol] = true;
                st.push({nextRow,nextCol,1});
        }else{
            st.top().dir++;
        }
    }

    if(!found){
        cout << "no\n";
        return 0;
    }

    stack<step> out;
    while(!st.empty()){
        out.push(st.top());
        st.pop();
    }

    bool first = true;
    while(!out.empty()){
        step s = out.top();
        out.pop();
        if(!first) cout << ",";
        first = false;
        cout << "(" << s.row << "," << s.col << "," << s.dir << ")";
    }
    cout << "\n";

    return 0;
}