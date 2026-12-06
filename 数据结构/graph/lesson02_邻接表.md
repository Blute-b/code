# 第 2 课：邻接表——先看懂一条链

配合课件第 25、27、28 页，仍使用上一课的六顶点带权无向图。

邻接矩阵给每一对顶点都留一个格子；邻接表给每个顶点建立一条链，只记录实际存在的边。顶点表是数组，每个表头通过 firstarc 指向自己的邻接链。

本节先手动搭出 V1 的链。其余顶点的链暂未建立，不能把程序当作完整无向图，也不能据此统计整图边数。下一步再学如何建立全部链。

```text
vertices[0]（V1）
  firstarc → [1,8] → [3,7] → [4,4] → [5,9] → nullptr
              V2      V4      V5      V6
```

每个方括号是一个边结点，里面列出“邻接顶点下标、权值”。每个箭头由 nextarc 保存。

## 三层结构

- ALGraph：整张图，包括顶点表 vertices、顶点数 vexnum、边数 arcnum。
- VNode：一个顶点的表头，data 保存名称，firstarc 指向第一个边结点。
- ArcNode：一个边结点，adjvex 保存邻接顶点在顶点表中的下标，info 保存权值，nextarc 指向同一条链的下一个边结点。

特别注意：nextarc 指向下一个边结点，并非指向邻接顶点的 VNode。要找到邻接顶点，使用 vertices[p->adjvex]。

## 对照代码读

```cpp
ArcNode a{1, 8, nullptr};
g.vertices[0].firstarc = &a;
```

a 记录 V1—V2：V2 的数组下标是 1，权值是 8。第二句让 V1 的表头指向 a。

```cpp
a.nextarc = &b;
```

让 a 指向下一条边的结点 b，b 记录 V1—V4。链表末尾用 nullptr 表示结束。这里的链接方法和之前 tree 中用地址连接结点的方法相同。

## 沿链访问

先让 p 指向 firstarc。只要 p 不为空，就读取当前边结点，再执行 p = p->nextarc 向后移动。这与遍历单链表相同。

输出应为 V2(8)、V4(7)、V5(4)、V6(9)，V1 的度为 4。链中邻接点的排列顺序可以不同，仍表示同一组边。

无向图完整建表时，V1 的链中有 V2，V2 的链中也必须有 V1；一条无向边对应两个边结点，边数仍只算一次。

## 运行

```powershell
Set-Location -LiteralPath 'D:\desktop\code\数据结构\graph'
g++ -std=c++17 -Wall -Wextra -pedantic lesson02_AdjacencyList.cpp -o output/lesson02_AdjacencyList.exe
.\output\lesson02_AdjacencyList.exe
```

先思考：a.adjvex 为什么填 1 而不是 2？理解后再看 while 循环，不用一次学完整张图的建表过程。
