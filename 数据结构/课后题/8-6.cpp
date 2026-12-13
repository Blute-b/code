#include <iostream>
using namespace std;

#define MAXSIZE 100

struct SqList {
    int r[MAXSIZE];
    int length;
};

void CountSort(SqList A, SqList &B) {
    for (int i = 0; i < A.length; ++i) {
        int c = 0;
        for (int j = 0; j < A.length; ++j) {
            if (A.r[j] < A.r[i]) {
                ++c;
            }
        }
        B.r[c] = A.r[i];
    }
    B.length = A.length;
}

int main() {
    SqList A, B;
    cin >> A.length;
    for (int i = 0; i < A.length; ++i) {
        cin >> A.r[i];
    }
    CountSort(A, B);
    for (int i = 0; i < B.length; ++i) {
        cout << B.r[i] << (i < B.length - 1 ? " " : "\n");
    }
    return 0;
}