#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main()
{
    int t;
    cin >> t;

    while(t--){
        string s;
        cin >> s;

        stack<char> st;
        bool ok = true;

        for(int i = 0 ; s[i] != '\0' ; i++){
            char c = s[i];

            if(c == '(' || c == '[' || c == '{'){
                st.push(c);
            }else{
                if(st.empty()){
                    ok = false;
                    break;
                }

                char left = st.top();
                if((c == ')' && left == '(')
                   || (c == ']' && left == '[')
                   || (c == '}' && left == '{')){
                    st.pop();
                }else{
                    ok = false;
                    break;
                }
            }
        }

        if(ok && st.empty()){
            cout << "yes\n";
        }else{
            cout << "no\n";
        }
    }

    return 0;
}