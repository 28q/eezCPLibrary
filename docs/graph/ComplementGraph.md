---
title: 補グラフの BFS・連結成分
documentation_of: ../../daily/graph/ComplementGraph.hpp
---

無向グラフの辺リストに対し、元のグラフで結ばれていない頂点対を辺とする補グラフの連結成分と、指定始点からの最短距離を求める。

頂点は 0 始まり。補グラフには自己ループを作らない。入力の重複辺と自己ループは結果に影響しない。

## API

- `ComplementGraph(n,edges)`: 元の無向辺 `(u,v)` のリストを渡す。
- `components()`: 各頂点の成分番号 `component` と、成分ごとの頂点列 `groups`。
- `bfs(s)`: 元の辺ではなく**補グラフの辺**を通る、始点からの最短距離 `distance` とその直前頂点 `parent`。到達不能と直前頂点なしは `-1`。

## 計算量

頂点数 $N$、入力辺数 $M$ として、構築・各操作ともに $O(N+M)$ 時間、領域 $O(N+M)$。
未訪問頂点を調べたとき、補辺なら訪問済みに移し、そうでなければ必ず元の辺が一本ある。このため、補辺を列挙しなくても全走査回数は $O(N+M)$。

```cpp
#include "daily/graph/ComplementGraph.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1} };
    eez::daily::ComplementGraph g(3,e);
    return !(g.components().groups.size()==1 && g.bfs(0).distance[1]==2);
}
```
