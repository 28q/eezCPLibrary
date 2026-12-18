---
title: 非負辺の最短路：BFS・0–1 BFS・Dijkstra
documentation_of: ../../daily/graph/ShortestPath.hpp
---

## API

- 全辺を 1 歩と数える場合は、通常の隣接リスト `vector<vector<int>>` と始点を `bfs(g, s)` に渡す。
- `WeightedDigraph g(n)`。辺は `g[u].push_back({v, cost})` で追加する。
- `dijkstra(g, s)`、`zero_one_bfs(g, s)`：`s` は頂点、または `vector<int>`。始点リストは空でも重複してもよい。
- `dist[v]` は `optional<int64_t>`。経路がない場合と、最短距離が表現上限を超える場合は `nullopt`。
- `parent[v]` は親頂点（始点と未到達は −1）。`path(v)` は始点からの頂点列。未到達なら空、始点なら 1 頂点。

## 計算量

Dijkstra $\mathrm{O}(S+(N+M)\log(N+M))$、BFS・0–1 BFS $\mathrm{O}(S+N+M)$。

始点リストの長さを $S$ とする。探索の補助領域は $\mathrm{O}(N+M)$、経路復元は出力長に比例する。Dijkstra は平行辺も許すため、ヒープのサイズを辺数込みで評価している。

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
