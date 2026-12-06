/*
问题描述
将稀疏矩阵A的非零元以行序为主序的顺序存于一维数组V中，
并用二维数组B表示A中的相应元素是否为零元素，例如：
  [15  0  0 22]
A=[ 0 -6  0  0]
  [ 9  0  0  0]
                        [1 0 0 1]
可用 V=(15,22,-6,9)和  B=[0 1 0 0]表示。
                        [1 0 0 0]

编程实现上述表示法的矩阵加法运算。
输入格式
	首先输入两个整数n和m，为矩阵维数，然后输入两个矩阵的值B1、V1和B2、V2。
输出格式
	输出矩阵运算结果B、V。
样例输入
3 4
1 0 0 1
0 1 0 0
1 0 0 0
15 22 -6 9
0 1 1 0
0 1 1 0
1 0 0 1
3 2 6 2 -5 8
样例输出
1 1 1 1
0 0 1 0
1 0 0 1
15 3 2 22 2 4 8

*/

#include <iostream>
using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;

    int pos1[n * m], value1[n * m];
    int pos2[n * m], value2[n * m];

    for (int i = 0; i < n * m; i++) {
        cin >> pos1[i];
    }

    for (int i = 0; i < n * m; i++) {
        if (pos1[i] == 1) {
            cin >> value1[i];
        } else {
            value1[i] = 0;
        }
    }

    for (int i = 0; i < n * m; i++) {
        cin >> pos2[i];
    }

    for (int i = 0; i < n * m; i++) {
        if (pos2[i] == 1) {
            cin >> value2[i];
        } else {
            value2[i] = 0;
        }
    }

    for (int i = 0; i < n * m; i++) {
        value1[i] = value1[i] + value2[i];
        pos1[i] = (value1[i] != 0);
    }

    for (int i = 0; i < n * m; i++) {
        if (i % m != 0) {
            cout << ' ';
        }
        cout << pos1[i];
        if ((i + 1) % m == 0) {
            cout << '\n';
        }
    }

    bool first = true;
    for (int i = 0; i < n * m; i++) {
        if (pos1[i] == 1) {
            if (!first) {
                cout << ' ';
            }
            cout << value1[i];
            first = false;
        }
    }
    cout << '\n';

    return 0;
}