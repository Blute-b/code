#include <iostream>
using namespace std;

#define MAXSIZE 5

typedef int SElemType;

typedef struct {
    SElemType *Q;
    int front;
    int rear;
    int m;
    int tag;
} CircularQueue;

int InitQueue(CircularQueue *cq, int m) {
    cq->Q = new SElemType[m];
    if (cq->Q == NULL) {
        return 0;
    }
    cq->m = m;
    cq->front = 0;
    cq->rear = 0;
    cq->tag = 0;
    return 1;
}

int QueueEmpty(CircularQueue cq) {
    if (cq.front == cq.rear && cq.tag == 0) {
        return 1;
    }
    return 0;
}

int QueueFull(CircularQueue cq) {
    if (cq.front == cq.rear && cq.tag == 1) {
        return 1;
    }
    return 0;
}

int Enqueue(CircularQueue *cq, SElemType x) {
    if (QueueFull(*cq) == 1) {
        return 0;
    }
    cq->Q[cq->rear] = x;
    cq->rear = (cq->rear + 1) % cq->m;
    if (cq->rear == cq->front) {
        cq->tag = 1;
    }
    return 1;
}

int Dequeue(CircularQueue *cq, SElemType *x) {
    if (QueueEmpty(*cq) == 1) {
        return 0;
    }
    *x = cq->Q[cq->front];
    cq->front = (cq->front + 1) % cq->m;
    if (cq->front == cq->rear) {
        cq->tag = 0;
    }
    return 1;
}

int main() {
    CircularQueue cq;
    SElemType x;
    int op;

    InitQueue(&cq, MAXSIZE);

    cout << "--- 循环队列操作菜单 ---" << endl;
    cout << "1: 入队 (格式: 1 元素值)" << endl;
    cout << "2: 出队 (格式: 2)" << endl;
    cout << "3: 打印队列 (格式: 3)" << endl;
    cout << "4: 打印队头队尾及tag状态 (格式: 4)" << endl;
    cout << "0: 退出 (格式: 0)" << endl;

    while (1) {
        cout << "请选择操作及参数: ";
        cin >> op;

        if (op == 0) {
            cout << "程序结束" << endl;
            break;
        } else if (op == 1) {
            cin >> x;
            if (Enqueue(&cq, x) == 1) {
                cout << "入队成功" << endl;
            } else {
                cout << "入队失败，队列已满" << endl;
            }
        } else if (op == 2) {
            if (Dequeue(&cq, &x) == 1) {
                cout << "出队成功，元素为: " << x << endl;
            } else {
                cout << "出队失败，队列为空" << endl;
            }
        } else if (op == 3) {
            cout << "队列元素: ";
            if (cq.front == cq.rear && cq.tag == 0) {
                cout << "空";
            } else {
                int i = cq.front;
                while (i != cq.rear) {
                    cout << cq.Q[i] << " ";
                    i = (i + 1) % cq.m;
                }
            }
            cout << endl;
        } else if (op == 4) {
            cout << "front=" << cq.front << ", rear=" << cq.rear << ", tag=" << cq.tag << endl;
        } else {
            cout << "输入错误，请重新输入" << endl;
        }
    }

    delete[] cq.Q;
    return 0;
}