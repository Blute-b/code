#include <iostream>
#include <stack>
using namespace std;

int main()
{
    int n;
    cin >> n;

    stack<int> st;
    int nextNum = 1;

    for(int i = 1 ; i <= n ; i++){
        int x;
        cin >> x;

        while(nextNum <= n && nextNum <= x){
            st.push(nextNum);
            nextNum++;
        }

        if(st.empty() || st.top() != x){
            cout << "no\n";
            return 0;
        }

        st.pop();
    }

    cout << "yes\n";
    return 0;
}