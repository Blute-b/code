#include <iostream>
#include <string>
using namespace std;

bool checkSequence(string s) {
    int count = 0;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == 'I') {
            count++;
        } else if (s[i] == 'O') {
            count--;
            if (count < 0) {
                return false;
            }
        }
    }
    if (count == 0) {
        return true;
    } else {
        return false;
    }
}

int main() {
    string s;
    
    cout << "请输入操作序列(仅包含大写字母I和O): ";
    cin >> s;

    if (checkSequence(s)) {
        cout << "合法序列" << endl;
    } else {
        cout << "非法序列" << endl;
    }

    return 0;
}