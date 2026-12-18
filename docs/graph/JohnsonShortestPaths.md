---
title: 疎な有向グラフの負辺つき最短路
documentation_of: ../../daily/graph/JohnsonShortestPaths.hpp
---

負辺を許し、負閉路のない有向グラフに対し、指定した各始点から全頂点までの最短距離と経路を求める。

頂点・辺番号は 0 始まり。グラフ中のどこにも負閉路がないことを前提とする。辺長は `long long`。

## API

- `JohnsonShortestPaths(n,edges)` に `JohnsonShortestPaths::Edge{from,to,cost}` の列を渡す。
- `from(s)`: 始点 $s$ から各頂点までの `distance`、経路上の直前頂点 `parent` と直前の入力辺番号 `parent_edge` を返す。
  未到達の距離は `nullopt`。始点と未到達頂点では `parent` は $-1$、`parent_edge` は `std::size_t` の最大値です。
- `row.edge_path(t)`: $s$ から $t$ までの最短路の入力辺番号列。未到達と始点への空経路では空列。`from` と `edge_path` に範囲外の頂点を渡すと `std::out_of_range`。

負閉路を検出したときは `std::invalid_argument`。ポテンシャル、変換後の辺長、探索中に試す候補距離などの中間値が `long long` の表現範囲を超える場合は `std::overflow_error`。
  最終的な最短距離がすべて範囲内でも、中間値の条件は必要です。負閉路の影響を分類する場合は `BellmanFord` を使う。

## 計算量

頂点数 $N$、辺数 $M$。前処理は Bellman–Ford 法で $O(NM+N+M)$。負辺がない場合は $O(N+M)$。
始点ごとに Dijkstra 法を実行し、時間 $O(N+M\log M)$（$M\le1$ では $O(N)$）。
構築済みグラフと一行分の作業領域は $O(N+M)$。
行は保存せず必要なものだけ計算する。経路復元は辺数に比例する。

```cpp
#include "daily/graph/JohnsonShortestPaths.hpp"
int main() {
    using G=eez::daily::JohnsonShortestPaths;
    std::vector<G::Edge> e = { {0,1,2}, {1,2,-3}, {0,2,0} };
    G g(3,e);
    auto r=g.from(0);
    return !(r.distance[2]==-1 && r.edge_path(2).size()==2 && !g.from(2).distance[0]);
}
```
