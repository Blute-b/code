/*
问题描述
对前缀表达式求值，其中操作数为正整数，运算符只包含+-*\/，
运算结果也为整数。如(42+8)*(36-6)+9/3的前缀表达式为：
+ * + 42 8 – 36 6 / 9 3。
输入说明：
	输入为一行，一个字符串表示的前缀表达式，
    如：+ * + 42 8 – 36 6 / 9 3，表达式的长度不超过100，
    式中不同元素之间用空格隔开。
输出说明：
输出表达式的值（这里只考虑计算结果为整数的情况）。
输入样例：
+ * + 42 8 – 36 6 / 9 3
输出样例
1503
提示
从右到左倒过来处理字符串，采用栈作为辅助存储结构，碰到操作数则入栈，
碰到操作符则连续两次出栈，然后进行计算，所得结果入栈，直至整个字符串处理完毕。
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {
    string line;
    getline(cin, line);

    stack<long long> numbers;
    int length = line.size();
    int i = length - 1;

    while (i >= 0) {
        // 跳过空格
        if (line[i] == ' ') {
            i--;
            continue;
        }

        // 记住这一项的右端，再向左找到空格
        int end = i;
        while (i >= 0 && line[i] != ' ') {
            i--;
        }
        string token = line.substr(i + 1, end - i);

        if (token[0] >= '0' && token[0] <= '9') {
            numbers.push(stoll(token));  // 例如把 "42" 转成 42
        } else {
            // 第一次弹出的是左操作数
            long long left = numbers.top();
            numbers.pop();

            long long right = numbers.top();
            numbers.pop();

            if (token == "+") {
                numbers.push(left + right);
            } else if (token == "-" || token == "–") {
                numbers.push(left - right);
            } else if (token == "*") {
                numbers.push(left * right);
            } else if (token == "/") {
                numbers.push(left / right);
            }
        }
    }

    cout << numbers.top() << '\n';
    return 0;
}
