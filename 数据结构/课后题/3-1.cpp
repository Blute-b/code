#include <iostream>
using namespace std;

#define MAXSIZE 5

typedef int SElemType;

typedef struct {
    int top[2], bot[2];
    SElemType *V;
    int m;
} DblStack;

int InitDblStack(DblStack *S, int m) {
    S->V = new SElemType[m];
    if (S->V == NULL) {
        return 0;
    }
    S->m = m;
    S->bot[0] = 0;
    S->top[0] = -1;
    S->bot[1] = m - 1;
    S->top[1] = m;
    return 1;
}

int StackEmpty(DblStack S, int i) {
    if (i == 0) {
        if (S.top[0] == -1) {
            return 1;
        } else {
            return 0;
        }
    } else if (i == 1) {
        if (S.top[1] == S.m) {
            return 1;
        } else {
            return 0;
        }
    }
    return -1;
}

int StackFull(DblStack S) {
    if (S.top[0] + 1 == S.top[1]) {
        return 1;
    } else {
        return 0;
    }
}

int Push(DblStack *S, int i, SElemType x) {
    if (StackFull(*S) == 1) {
        return 0;
    }
    
    if (i == 0) {
        S->top[0]++;
        S->V[S->top[0]] = x;
        return 1;
    } else if (i == 1) {
        S->top[1]--;
        S->V[S->top[1]] = x;
        return 1;
    }
    return 0;
}

int Pop(DblStack *S, int i, SElemType *x) {
    if (StackEmpty(*S, i) == 1) {
        return 0;
    }
    
    if (i == 0) {
        *x = S->V[S->top[0]];
        S->top[0]--;
        return 1;
    } else if (i == 1) {
        *x = S->V[S->top[1]];
        S->top[1]++;
        return 1;
    }
    return 0;
}

int main() {
    DblStack S;
    SElemType x;
    int op;
    int stack_no;

    InitDblStack(&S, MAXSIZE);

    cout << "--- 双栈操作菜单 ---" << endl;
    cout << "1: 入栈 (格式: 1 栈号 元素值)" << endl;
    cout << "2: 出栈 (格式: 2 栈号)" << endl;
    cout << "3: 判空 (格式: 3 栈号)" << endl;
    cout << "4: 判满 (格式: 4)" << endl;
    cout << "0: 退出 (格式: 0)" << endl;

    while (1) {
        cout << "请选择操作及参数: ";
        cin >> op;

        if (op == 0) {
            cout << "程序结束" << endl;
            break;
        } else if (op == 1) {
            cin >> stack_no >> x;
            if (Push(&S, stack_no, x) == 1) {
                cout << stack_no << "号栈入栈成功" << endl;
            } else {
                cout << "入栈失败，栈已满" << endl;
            }
        } else if (op == 2) {
            cin >> stack_no;
            if (Pop(&S, stack_no, &x) == 1) {
                cout << stack_no << "号栈出栈成功，元素为: " << x << endl;
            } else {
                cout << "出栈失败，栈为空" << endl;
            }
        } else if (op == 3) {
            cin >> stack_no;
            if (StackEmpty(S, stack_no) == 1) {
                cout << stack_no << "号栈为空" << endl;
            } else {
                cout << stack_no << "号栈不为空" << endl;
            }
        } else if (op == 4) {
            if (StackFull(S) == 1) {
                cout << "双栈已满" << endl;
            } else {
                cout << "双栈未满" << endl;
            }
        } else {
            cout << "输入错误，请重新输入" << endl;
        }
    }

    delete[] S.V;
    return 0;
}