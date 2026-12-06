#include <stdio.h>

int checkDistinct(int a[][100], int m, int n) {
    int total = m * n;
    
    for (int i = 0; i < total - 1; i++) {
        for (int j = i + 1; j < total; j++) {
            int row1 = i / n, col1 = i % n; 
            int row2 = j / n, col2 = j % n;
            
            if (a[row1][col1] == a[row2][col2]) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int a1[3][100] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    
    int a2[3][100] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 2, 9} 
    };
    
    if (checkDistinct(a1, 3, 3)) {
        printf("矩阵 a1 的结果: yes\n");
    } else {
        printf("矩阵 a1 的结果: no\n");
    }

    if (checkDistinct(a2, 3, 3)) {
        printf("矩阵 a2 的结果: yes\n");
    } else {
        printf("矩阵 a2 的结果: no\n");
    }

    return 0;
}