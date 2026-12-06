# 第 3 课：十字链表

使用你提供的有向图，保留 using namespace std;。本课先手动连接，读懂指针后再学循环建表。

## 1. 为什么增加一种结构

之前的有向图邻接表把每个顶点的出边串在一起，查出边很方便；查入边通常需要扫描其他顶点的链。

十字链表让每个顶点同时保留两个入口：firstout 找出边，firstin 找入边。一条弧仍然只建立一个结点，但结点内有两个指针，分别把它串进出边链、入边链。

这里的“十字”指两种链共享同一个弧结点，不是图上的边必须交叉。

## 2. 图片中的 7 条弧

| 弧 | 方向 | tailvex（起点下标） | headvex（终点下标） |
| --- | --- | --- | --- |
| e1 | V1 → V2 | 0 | 1 |
| e2 | V1 → V3 | 0 | 2 |
| e3 | V3 → V1 | 2 | 0 |
| e4 | V3 → V4 | 2 | 3 |
| e5 | V4 → V1 | 3 | 0 |
| e6 | V4 → V2 | 3 | 1 |
| e7 | V4 → V3 | 3 | 2 |

V1→V3 与 V3→V1 是两条独立的有向边，不是同一条边复制两次。图片里的 e1～e7 是名称，不是权值，代码中的 id 只是方便显示。

## 3. 三层结构怎么对应

沿用邻接表的三层思路：

- ArcBox：一个弧结点，存起点、终点，以及两个链指针。
- VexNode：一个顶点，存名称以及入边链和出边链的入口。
- OLGraph：整张图，存顶点数组、顶点数和弧数。

ArcBox 的字段：

```cpp
int tailvex;    // 起点下标（tail 是弧尾）
int headvex;    // 终点下标（head 是箭头所在的弧头）
ArcBox* hlink;  // 下一条终点相同的弧
ArcBox* tlink;  // 下一条起点相同的弧
```

记法：出边起点相同，沿 tlink；入边终点相同，沿 hlink。它们指向弧结点，不是顶点结点。

## 4. 完整的链

出边链（以下箭头表示链指针 tlink）：

```text
V1.firstout → e1 → e2 → nullptr
V2.firstout → nullptr
V3.firstout → e3 → e4 → nullptr
V4.firstout → e5 → e6 → e7 → nullptr
```

入边链（以下箭头表示链指针 hlink）：

```text
V1.firstin → e3 → e5 → nullptr
V2.firstin → e1 → e6 → nullptr
V3.firstin → e2 → e7 → nullptr
V4.firstin → e4 → nullptr
```

两组链中的同名 e 结点是同一个对象。链的顺序可以更换，只要每条链里的弧属于对应顶点即可。

## 5. 重点跟踪 e1

```cpp
ArcBox e1{0, 1, nullptr, nullptr, 1};
g.vertices[0].firstout = &e1;
g.vertices[1].firstin = &e1;
e1.tlink = &e2;
e1.hlink = &e6;
```

e1 是 V1→V2：

- 从 V1 找出边会到 e1，再沿 tlink 到 e2，因为 e2 也从 V1 出发。
- 从 V2 找入边也会到同一个 e1，再沿 hlink 到 e6，因为 e6 也指向 V2。

因此 e1 可以从两个入口找到，但内存中只有一个 e1。这就是十字链表最关键的地方。

## 6. 建表与遍历顺序

打开 lesson03_OrthogonalList.cpp：先创建 7 个弧结点，再连接所有出边链，然后连接所有入边链。最后输出每个顶点的入边、出边与度。

出边遍历从 firstout 开始，每次 p = p->tlink；入边遍历从 firstin 开始，每次 p = p->hlink。不要混用，否则会走到其他顶点的链中。

| 顶点 | 出度 | 入度 |
| --- | --- | --- |
| V1 | 2 | 2 |
| V2 | 0 | 2 |
| V3 | 2 | 2 |
| V4 | 3 | 1 |
| 合计 | 7 | 7 |

有向图的出度总和、入度总和分别都等于弧数 7。

## 7. 运行

```powershell
Set-Location -LiteralPath 'D:\desktop\code\数据结构\graph'
New-Item -ItemType Directory -Force output | Out-Null
g++ -std=c++17 -Wall -Wextra -pedantic lesson03_OrthogonalList.cpp -o output/lesson03_OrthogonalList.exe
.\output\lesson03_OrthogonalList.exe
```

这里使用 main 内的局部弧结点，整个建表和遍历都在它们有效期间完成。之后若改成函数动态建表，再讨论 new、插入与释放，不能把局部弧结点的地址返回给调用者使用。
