/*
括号匹配检测
假设表达式中只包含三种括号：圆括号、方括号和花括号。对输入的一串由括号组成的字符串,判断其匹配情况，如([{}])或({[][()]})等均为匹配,而{[]})}或{[()]或([]}均为不匹配；若括号可以成功匹配，则输出yes，否则输出no。


输入格式:
测试数据有多组，第一行包含一个整数T（1≤T≤100），表示测试字符串的数量。
对于每组测试，输入一个由圆、方、花括号符构成的字符串（长度不超过30）。
输出格式:
对于每组测试，若括号可以成功匹配，则输出yes，否则输出no。

输入样例:
4
({})
{{}}
({[]})
}{

输出样例:
yes
yes
yes
no
*/

#include <iostream>
#include <cstring>

using namespace std;

typedef struct{
    char *base;
    char *top;
    int stacksize;
}Stack;

bool init(Stack &s){
    s.base = new char[100];
    if(!s.base) return false;
    s.top = s.base;
    s.stacksize = 100;
    return true;
}

bool empty(Stack s){
    return s.top == s.base;
}

bool push(Stack &s , char e){
    if(s.top - s.base >= 100) return false;
    *s.top++ = e;
    return true;
}

bool top(Stack &s,char &e){
    if(s.top == s.base) return false;
    e = *(s.top - 1);
    return true;
}


bool check(char *exp){
    Stack s;
    init(s);

    for(int i = 0 ; exp[i] != '\0' ; i++){
        char c = exp[i];

        if(c == '(' || c == '[' || c == '{'){
            push(s,c);
        }
        else if(c == ')' || c == ']' || c == '}'){
            if(empty(s)){
                return false;
            }

            char topchar;
            top(s,topchar);

            if((c == ')' && topchar == '(') || (c == ']' && topchar == '[') || (c == '}' && topchar == '{')){
                s.top--;
            }else{
                return false;
            }
        }
    }

    return empty(s);
}

int main(){
    int t;
    cin >> t;
    while(t--){
        char exp[35];
        cin >> exp;
        if(check(exp)){
            cout << "yes" << endl;
        }else{
            cout << "no" << endl;
        }
    }
    return 0;
}