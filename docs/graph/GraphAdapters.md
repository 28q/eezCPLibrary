---
title: 共通グラフの負辺最短路・全点対最短路・フロー用アダプタ
documentation_of: ../../daily/graph/GraphAdapters.hpp
---

整数重みの `Graph` を既存の 64 ビット実装に渡す。
入力と辺の保存は共通化し、負辺や負閉路、最大流・最小費用流ではそれぞれの専用実装を使う。

## API

| API | 結果 |
| --- | --- |
| `weighted_digraph(g)` | 既存の `WeightedDigraph`。最短路・Johnson 等に渡せる。 |
| `bellman_ford(g,source)` | `BellmanFordResult`。到達不能・有限・負の無限大を区別する。 |
| `floyd_warshall(g)` | `FloydWarshall`。全点対の状態・距離・頂点経路を問い合わせる。 |
| `max_flow_network(g)` | 有向専用。辺の重みを容量とした独立した `MaxFlow`。 |
| `min_cost_flow_network(g,capacity)` | 有向専用。重みを単位費用、`capacity(id)` を容量とした独立した `MinCostFlow`。 |

重みと容量には標準の整数型（`int`・`long long`・対応する符号なし型など）を使う。
`long long` に収まらない値は切り捨てず `overflow_error`。
負の容量など、アルゴリズム固有の不正条件は元の実装に従って例外になる。
浮動小数点の暗黙変換は提供しない。

無向グラフの最短路では、各論理辺を双方向の 2 本として渡す。
Bellman–Ford の `parent_edge` と `edge_path` は元の論理辺 ID に戻して返す。
親辺がない場合の `parent_edge` は `g.edge_count()`。`state` が有限の頂点だけで復元を使う。
負の無向辺は往復で負閉路になる。

フローのネットワークでは入力 ID とネットワークの辺 ID が一致する。
返したネットワークと元の `Graph` は独立している。
無向の容量は問題に応じた定義が必要なため、無向グラフからのフロー変換は提供しない。
非負容量の逆向き辺が必要なら、有向グラフに明示的に 2 辺追加する。

## 計算量と制約

変換自体は O(N+M) 時間・追加領域。
Bellman–Ford は O(NM)、Floyd–Warshall は O(N^3) 時間・O(N^2+M) 追加領域。
最短路計算中の符号付き 64 ビット加算が範囲外になる場合は例外になる。
負閉路の判定・復元・フロー計算の条件と計算量は
[BellmanFord](https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html)、[FloydWarshall](https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html)、
[MaxFlow](https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html)、[MinCostFlow](https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html) を参照。
`MinCostFlow` は負辺に対応するが、初期残余グラフの負閉路には対応しない。

## 使用例

```cpp
#include "daily/graph/GraphAdapters.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    DirectedGraph<> g(3);
    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, -1);
    g.add_edge(0, 2, 5);
    auto paths = bellman_ford(g, 0);
    assert(paths.distance[2] == 1);
    assert((paths.edge_path(2) == std::vector<std::size_t>{0, 1}));
    auto all = floyd_warshall(g);
    assert(all.distance(0, 2) == 1);
    std::vector<int> capacity{2, 2, 1};
    auto network = min_cost_flow_network(g, [&](int id){ return capacity[id]; });
    auto r = network.flow(0, 2, 3);
    assert(r.flow == 3 && r.cost == 7);
    DirectedGraph<> caps(2);
    caps.add_edge(0, 1, 8);
    auto maxflow = max_flow_network(caps);
    assert(maxflow.flow(0, 1) == 8);
}
```
