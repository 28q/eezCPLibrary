---
title: 非負辺の最短路：BFS・0–1 BFS・Dijkstra
documentation_of: ../../daily/graph/ShortestPath.hpp
---

非負の辺長を持つ有向グラフと始点集合に対して、いずれかの始点から各頂点までの最短距離と経路を求める。

## API

- `bfs(g,s)`：全辺を 1 歩と数えます。`g` は `vector<vector<int>>`。
- `WeightedDigraph g(n)`。辺は `g[u].push_back({v, cost})` で追加する。
- `dijkstra(g,s)`：非負の辺長。 `zero_one_bfs(g,s)`：辺長が $0$ または $1$。
- どの関数でも `s` は頂点または `vector<int>`。始点リストは空や重複を許します。
- `dist[v]` は `optional<int64_t>`。到達不能、または最短距離が `INT64_MAX` を超える場合は `nullopt`。上限ちょうどの距離は取得できます。
- `parent[v]` は親頂点（始点と未到達は −1）。`path(v)` は始点からの頂点列。未到達なら空、始点なら 1 頂点。

頂点番号は $0$ 始まり。重みの条件は全辺に必要です。探索で見た辺は検査しますが、未探索の辺は検査しません。

## 計算量

Dijkstra $O(S+(N+M)\log(N+M+2))$、BFS・0–1 BFS $O(S+N+M)$。

頂点数を $N$、辺数を $M$、始点リストの長さを $S$ とします。
探索の補助領域は $O(N+M)$。経路復元は出力長に比例し、復元先が未到達なら $O(1)$。
Dijkstra のヒープには各始点と距離を改善した各辺から要素が入るため、平行辺も数えます。

```cpp
#include "daily/graph/ShortestPath.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    WeightedDigraph g(3); g[0].push_back({1, 0}); g[1].push_back({2, 1});
    auto r = zero_one_bfs(g, 0);
    assert(r.dist[2] == 1 && (r.path(2) == std::vector<int>{0, 1, 2}));
}
```
