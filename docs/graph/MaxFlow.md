---
title: 最大流・最小カット
documentation_of: ../../daily/graph/MaxFlow.hpp
---

各辺に非負の容量をもつ有向グラフに対し、始点から終点まで流せる量の最大値を求める。

頂点は $0,\ldots,N-1$。平行辺、自己ループ、容量 $0$ を許す。
流量と容量は `long long`。

## API

- `MaxFlow(n)`、`add_edge(u,v,c)`: 容量 $c$ の有向辺を追加し、追加順の辺番号を返す。
- `flow(s,t,limit)`：現在の残余グラフに流量を追加し、この呼び出しの増分だけを返します。
  `limit` は非負で、省略時は `LLONG_MAX`。始点と終点は異なること。
- `edge(i)`: 入力辺の `from, to, capacity, flow`。 `edge_count()` は入力辺数。
- `min_cut(s)`：現在の残余グラフで $s$ から到達できる頂点のフラグ列。
  同じ $s,t$ で最大流まで流した後なら、最小カットの始点側になります。上限まで流しただけでは $t$ に到達できることがあります。

残余グラフは呼び出し間で保持されます。別の始点・終点の問題を独立に解くには、新しく構築します。総流量が `LLONG_MAX` を超える場合は分割して流し、総和を呼び出し側のより広い型で管理する。

## 計算量

頂点数 $N$、辺数 $M$ として、`flow` 一回は最悪 $O(N^2 M+N)$（辺があれば $O(N^2 M)$）、領域は $O(N+M)$。
`min_cut` は $O(N+M)$。レベルグラフの探索は再帰しない。

```cpp
#include "daily/graph/MaxFlow.hpp"
int main() {
    eez::daily::MaxFlow g(3);
    g.add_edge(0, 1, 4);
    g.add_edge(1, 2, 3);
    g.add_edge(0, 2, 1);
    return !(g.flow(0, 2) == 4 && !g.min_cut(0)[2]);
}
```
