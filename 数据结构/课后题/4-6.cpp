#include <stdio.h>

void movePositives(int A[], int n) {
    int left = 0;
    int right = n - 1;
    
    while (left < right) {
        
        while (left < right && A[left] >= 0) {
            left++;
        }
        
        while (left < right && A[right] < 0) {
            right--;
        }
        
        if (left < right) {
            int temp = A[left];
            A[left] = A[right];
            A[right] = temp;
            
        }
    }
}

void printArray(int A[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", A[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");
}

int main() {
    int A[] = {1, -2, 3, -4, 5, -6, -7, 8, 0};
    int n = sizeof(A) / sizeof(A[0]);
    
    printf("调整前: ");
    printArray(A, n);
    
    movePositives(A, n);
    
    printf("调整后: ");
    printArray(A, n);
    
    return 0;
}