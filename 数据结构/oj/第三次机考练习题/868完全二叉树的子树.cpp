/*
问题描述
    对一棵完全二叉树，采用自上而下、自左往右的方式从1开始编号，
    我们已知这个二叉树的最后一个结点是n，现在的问题是以结点m为根的子树一共包括多少个结点？
输入格式
	输入数据包括多行，每行给出一组测试数据，包括两个整数m，n (1 <= m <= n <= 1000000000)。0 0表示输入结束。
输出格式
	对于每一组测试数据，输出一行，该行包含一个整数，给出以结点m为根的子树中包括的结点的数目。
样例输入
	3 12
    0 0
样例输出
	4
*/

#include <iostream>
using namespace std;

int main()
{
    long long m,n;

    while(cin >> m >> n && (m != 0 || n != 0)){
        long long left = m;
        long long right = m;
        long long count = 0;

        while(left <= n){
            if(right <= n){
                count += right - left + 1;
            }else{
                count += n - left + 1;
            }

            left = left * 2;
            right = right * 2 + 1;
        }

        cout << count << endl;
    }

    return 0;
}
