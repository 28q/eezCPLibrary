---
title: 最短経路の必須頂点・辺 (ShortestPathCriticality)
documentation_of: ../../daily/graph/ShortestPathCriticality.hpp
---

非負重み付き有向グラフと始点が与えられる。各終点への全最短経路に共通する頂点・辺を求める。

## 問題例

始点から終点までのすべての最短路に共通する頂点・辺を求める。

最短距離を保つ辺を分割して辺 ID ごとの頂点に変え、支配木を作る。

## API

`ShortestPathCriticality(n, arcs, source)`: 非負の `int64_t` 重みを持つ `CriticalShortestArc{from,to,cost}` を受け取ります。
`distance(t)`：符号付き 64 ビットで表せる最短距離。なければ `nullopt`。
`vertex_required(t,v)` / `edge_required(t,i)`：表現可能な最短距離があり、すべての最短経路が指定の頂点・辺を通るか。
到達不能ならどちらも偽で、辺 ID は元の入力順の $0$ 始まりです。
`requirements(t)`: 必須頂点と必須辺 ID を、それぞれ始点側から並べたリスト。到達不能なら `nullopt`。
平行辺は入力番号で区別し、重み $0$ の閉路も許します。始点・終点も必須頂点に含まれます。
始点自身を終点にすると、その頂点一つ・必須辺なしになります。
最短距離が `int64_t` に収まらない頂点は到達不能と同じ扱いです。
範囲外の頂点・辺 ID は、終点が到達不能でも `std::out_of_range`。分割後の頂点数が `INT_MAX` 以上なら `std::length_error`。

## 計算量

構築 $O(N+M\log(N+M+2))$、領域 $O(N+M)$、判定 $O(1)$、列挙 $O(L)$（出力長）。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/graph/ShortestPathCriticality.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<CriticalShortestArc> arcs{ {0, 1, 2}, {1, 2, 3}, {0, 2, 6} };
    ShortestPathCriticality q(3, arcs, 0);
    assert(q.edge_required(2, 1));
}
```
