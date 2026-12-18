---
title: 負辺を含む単一始点最短路
documentation_of: ../../daily/graph/BellmanFord.hpp
---

負の辺長を許す有向グラフに対し、始点から各頂点までの最短距離を求める。到達不能と負閉路を経由して距離をいくらでも小さくできる場合を区別する。

頂点・辺番号は 0 始まり。辺長は `long long`。

## API

`bellman_ford(n, edges, s)` に `BellmanFordEdge{from,to,cost}` の列を渡す。

- `state[v]`: `unreachable`、`finite`、`negative_infinity` のいずれか。負の無限大になるのは、始点から到達できる負閉路からさらに到達できる頂点のみ。
- `distance[v]`、`parent[v]`、`parent_edge[v]`: 有限の場合のみ距離を参照できる。始点以外の有限頂点では最短路の直前頂点・辺も参照できる。
- `edge_path(v)`: 始点から頂点 $v$ までの最短路を入力辺番号の列で返す。有限でない場合と、始点自身への空の経路では空列になる。

途中の緩和で符号付き 64 ビットを超えると `std::overflow_error`。負閉路上の中間距離もこの制約に含む。

## 計算量

頂点数 $N$、辺数 $M$ として、時間 $O(NM+N)$、領域 $O(N+M)$。経路の復元は辺数 $L$ に対して $O(L)$。
緩和が止まれば早期終了する。$N$ 回目にも緩和される頂点からの到達範囲で負閉路の影響を判定する。

```cpp
#include "daily/graph/BellmanFord.hpp"
int main() {
    using namespace eez::daily;
    std::vector<BellmanFordEdge> edges = { {0, 1, 5}, {1, 2, -2}, {0, 2, 4} };
    auto r = bellman_ford(3, edges, 0);
    return !(r.distance[2] == 3 && r.edge_path(2).size() == 2);
}
```
