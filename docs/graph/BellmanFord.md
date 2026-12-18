---
title: 負辺を含む単一始点最短路
documentation_of: ../../daily/graph/BellmanFord.hpp
---

負の辺長を許す有向グラフに対し、始点から各頂点までの最短距離を求める。到達不能と負閉路を経由して距離をいくらでも小さくできる場合を区別する。

頂点・辺番号は $0$ 始まり。辺長は `long long`。有効な始点が必要なので、空グラフは対象外です。

## API

`bellman_ford(n, edges, s)` に `BellmanFordEdge{from,to,cost}` の列を渡す。

- `state[v]`: `unreachable`、`finite`、`negative_infinity` のいずれか。負の無限大になるのは、始点から到達できる負閉路からさらに到達できる頂点のみ。
- `distance[v]` は `long long` の配列の要素です。有限かどうかは必ず `state[v]` で判定します。
  有限でない頂点の `distance`、`parent`、`parent_edge` の値に意味はありません。
  始点以外の有限頂点では最短路の直前頂点と入力辺番号も参照できます。
- `edge_path(v)`: 始点から頂点 $v$ までの最短路を入力辺番号の列で返す。有限でない場合と、始点自身への空の経路では空列になる。

負の頂点数や存在しない始点は std::invalid_argument。辺端点と edge_path の復元先が範囲外なら std::out_of_range。
試した緩和の候補値が `long long` の範囲外なら `std::overflow_error`。
  実際に距離を改善しない候補や、負閉路の影響を受ける中間値にもこの条件が適用されます。

## 計算量

頂点数 $N$、辺数 $M$ として、時間 $O(NM)$、領域 $O(N+M)$。辺がない場合は時間 $O(N)$。
経路の復元は返す辺数 $L$ に対して $O(L)$（空なら定数時間）。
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
