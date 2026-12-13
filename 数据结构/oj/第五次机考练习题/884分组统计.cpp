/*
题目： 分组统计
问题描述
    先输入一组数，然后输入其分组，按照分组统计出现
    次数并输出，参见样例。
输入格式
    输入第一行表示样例数 m，对于每个样例，第一行为数
    的个数 n，接下来两行分别有 n 个数，第一行有 n 
    个数，第二行的 n 个数分别对应上一行每个数的分组，
    n 不超过 100。数和分组号的值都不超过 10000。
输出格式
    按顺序输出各个样例的结果。输出格式参见样例，
    按组号从小到大输出，组内数字也按编号从小到大输出。
样例输入
    1
    7
    3 2 3 8 8 2 3
    1 2 3 2 1 3 1

    2 2 3 3 3 8 8
    2 3 1 3 1 2 1
样例输出
    1={2=0,3=2,8=1}
    2={2=1,3=0,8=1}
    3={2=1,3=1,8=0}
样例说明
    无
*/

#include <iostream>
using namespace std;

struct Node {
    int num;
    int grp;
};

int main()
{
    int m;
    cin >> m;

    while(m--){
        int n;
        cin >> n;

        Node arr[105];
        int groups[105];

        for(int i = 0 ; i < n ; i++){
            cin >> arr[i].num;
        }
        for(int i = 0 ; i < n ; i++){
            cin >> arr[i].grp;
            groups[i] = arr[i].grp;
        }

        for(int i = 0 ; i < n - 1 ; i++){
            for(int j = 0 ; j < n - 1 - i ; j++){
                if(arr[j].num > arr[j + 1].num){
                    Node temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }


        for(int i = 0 ; i < n - 1 ; i++){
            for(int j = 0 ; j < n - 1 - i ; j++){
                if(groups[j] > groups[j + 1]){
                    int temp = groups[j];
                    groups[j] = groups[j + 1];
                    groups[j + 1] = temp;
                }
            }
        }

        
        for(int i = 0 ; i < n ; i++){
            if(i > 0 && groups[i] == groups[i - 1]){
                continue;
            }

            cout << groups[i] << "={";
            bool first = true;

            for(int j = 0 ; j < n ; j++){
                if(j > 0 && arr[j].num == arr[j - 1].num){
                    continue;
                }

                int cnt = 0;
                for(int k = 0 ; k < n ; k++){
                    if(arr[k].grp == groups[i] && arr[k].num == arr[j].num){
                        cnt++;
                    }
                }

                if(!first){
                    cout << ",";
                }
                cout << arr[j].num << "=" << cnt;
                first = false;
            }

            cout << "}" << endl;
        }
    }

    return 0;
}