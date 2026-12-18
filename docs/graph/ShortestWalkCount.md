---
title: 最短ウォークの個数と無限判定
documentation_of: ../../daily/graph/ShortestWalkCount.hpp
---

非負重み付き有向グラフと始点に対し、各頂点への最短距離と、その距離を実現するウォークの個数を求める。

辺・頂点の再訪を認め、平行辺の選択は別の方法とする。最短の途中に閉路を何度でも通れる場合は無限とする。距離は符号付き64ビットに収まる経路を対象にする。

## API

`count_shortest_walks(graph, source, modulus)` に `WeightedDigraph` と正の符号なし64ビット法を渡す。
- `paths.dist[v]`：最短距離の `optional<int64_t>`。到達不能または距離が型の上限を超える場合は `nullopt`。
  `paths.path(v)` で最短路を一つ復元できます。個数が無限でも最短距離が有限なら復元できます。
- `infinite[v]`: 最短ウォークが無限個なら真。
- `count[v]`：有限のときの剰余。未到達・無限のときも $0$ なので、この値だけで区別しないでください。
  初期の空ウォークも数え、法 $1$ では有限の答えも常に $0$ です。

法 $0$ や負辺は `std::invalid_argument`、範囲外の始点・辺端点は `std::out_of_range`。始点から到達できない成分の辺も検査します。

## 計算量

時間 $O((N+M)\log(N+M+2))$、追加領域 $O(N+M)$。Dijkstra の距離を実現する辺だけを残し、強連結成分で閉路を識別して縮約 DAG 上で伝播する。

```cpp
#include "daily/graph/ShortestWalkCount.hpp"
int main() {
    eez::daily::WeightedDigraph g={ { {1,0},{2,2} },{ {1,0},{2,2} },{} };
    auto r=eez::daily::count_shortest_walks(g,0,998244353);
    return !(!r.infinite[0] && r.infinite[1] && r.infinite[2]);
}
```
