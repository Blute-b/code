#include <iostream>
using namespace std;

int Partition(int r[], int low, int high) {
    int pivot = r[low];
    while (low < high) {
        while (low < high && r[high] >= pivot) --high;
        r[low] = r[high];
        while (low < high && r[low] <= pivot) ++low;
        r[high] = r[low];
    }
    r[low] = pivot;
    return low;
}

void QuickSearch(int r[], int n, int key) {
    int low = 1, high = n;
    while (low <= high) {
        int pivotloc = Partition(r, low, high);
        if (r[pivotloc] == key) {
            cout << "Î»ÖÃ: " << pivotloc << ", ¹Ø¼ü×ÖÖµ: " << r[pivotloc] << endl;
            return;
        } else if (key < r[pivotloc]) {
            high = pivotloc - 1;
        } else {
            low = pivotloc + 1;
        }
    }
    cout << "not find" << endl;
}

int main() {
    int n, key, r[105];
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> r[i];
    }
    cin >> key;
    QuickSearch(r, n, key);
    return 0;
}