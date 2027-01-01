---
title: 共通グラフの探索・経路復元・連結成分・全域森
documentation_of: ../../daily/graph/GraphAlgorithms.hpp
---

`Graph` に対して探索・最短路・連結成分・橋・関節点・二部判定・全域森・オイラー路分解を呼ぶ。
元の入力辺 ID を返すため、平行辺がある場合も使用した辺を一意に特定できる。
`GraphAlgorithms.hpp` は `Graph.hpp` と必要な普段使いの実装を含む。C++20、追加フラグ不要。

## 最短路と復元

| API | 条件 | 時間 |
| --- | --- | --- |
| `bfs(g,sources)` | 重みに関係なく各辺を 1 歩と数える | O(S+N+M) |
| `zero_one_bfs(g,sources)` | 全辺の重みが厳密に 0 または 1 | O(S+N+M) |
| `dijkstra(g,sources)` | 全辺の重みが非負・有限 | O(S+(N+M) log(N+M+2)) |

`sources` は 1 頂点または `vector<int>`。空・重複を許す。
BFS の結果は `GraphPaths<int>`、重み付きの結果は `GraphPaths<Cost>`。
重み付き探索は `bool` を除く標準の整数型・浮動小数点型を受け取る。
重み条件は到達不能な辺を含め全辺を検査し、不正なら `invalid_argument`。
範囲外の始点は `out_of_range`。

- `r.dist[v]`：`optional<Distance>`。到達不能・距離が型の最大値を超える場合は `nullopt`。最大値ちょうども有効。
- `r.parent[v]` / `r.parent_edge[v]`：親頂点・入力の辺 ID。始点と未到達では -1。
- `r.root[v]`：選ばれた始点。未到達では -1。
- `r.path(v)`：始点から v までの頂点列。始点自身なら 1 頂点、未到達なら空。
- `r.edge_path(v)`：同じ経路の辺 ID 列。始点自身と未到達は空。

同距離の候補では先に得た経路を保つ。特定の始点・辞書順の経路を優先する保証はない。
浮動小数点は通常の丸めと厳密な大小比較を使う。epsilon 比較は行わない。
結果の配列は読み取り用として扱う。
補助領域は O(N+M+S)、復元は経路長に比例する。

## DFS と構造

`dfs_forest(g, roots={})` は指定した根を先に処理し、その後は未訪問頂点を番号順に根にする。
全頂点を訪問するため、指定した根から到達しない頂点も結果に含む。
再帰を使わず O(S+N+M) 時間・領域。

返り値 `GraphDFS` の配列は次のとおり。

- `preorder` / `postorder`：進入順・退出順の頂点列。
- `parent` / `parent_edge`：DFS 森の親頂点・辺 ID。根では -1。
- `root` / `depth`：DFS 木の根と、根からの木上の深さ。
- `tin` / `tout`：v の DFS 部分木は `preorder[tin[v]..tout[v])`。

| API | 意味・結果 | 時間 |
| --- | --- | --- |
| `connected_components(g)` | 頂点集合の列。有向グラフでは向きを無視した弱連結成分。 | O(N+M alpha(N)) |
| `scc_ids(g)` | 強連結成分の個数と頂点ごとの ID。成分間の辺に沿って ID が増加。 | O(N+M) |
| `strongly_connected_components(g)` | ID・頂点集合・重複を除いた縮約 DAG。 | O(N+M) |
| `topological_sort(g,lexicographic=false)` | 有向専用。順序・一意性・閉路の頂点列。 | O(N+M)、辞書順なら O(M+N log N) |
| `lowlink(g)` | 無向専用。橋・関節点・二辺連結成分・橋の森。 | O(N+M) |
| `bipartite_coloring(g)` | 向きを無視した二部彩色、または奇閉路の頂点・辺 ID。 | O(N+M) |
| `kruskal_forest(g,before={})` | 無向専用。全域森の辺 ID と連結成分数。 | O(N+M log(M+2)) |
| `minimum_euler_trail_cover(g)` | 全辺を一度ずつ使う最少本数のオイラー路分解。 | O(N+M) |

各構造の詳しいフィールドと条件は元の
[SCC](https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html)、[トポロジカルソート](https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html)、
[Lowlink](https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html)、[二部彩色](https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html)、[Kruskal](https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html)、
[オイラー路分解](https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html) と同じ。
無向専用・有向専用の API を異なる種類のグラフに呼ぶとコンパイルできない。

Kruskal の重み型は比較可能ならよい。浮動小数点の非有限値は拒否する。
同重みでは入力 ID の小さい辺を優先する。
`std::greater<>{}` を渡すと最大全域森。重みの総和は返さず、利用者が適切な型で足す。
負辺・平行辺・自己ループ・非連結グラフにも対応する。

## 使用例

```cpp
#include "daily/graph/GraphAlgorithms.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    UndirectedGraph<> g(5);
    g.add_edge(0, 1, 4); // ID 0
    g.add_edge(0, 1, 1); // ID 1: 平行辺
    g.add_edge(1, 2, 0); // ID 2
    g.add_edge(2, 3, 2); // ID 3
    auto r = dijkstra(g, 0);
    assert(r.dist[3] == 3 && !r.dist[4]);
    assert((r.edge_path(3) == std::vector<int>{1, 2, 3}));
    assert((r.path(3) == std::vector<int>{0, 1, 2, 3}));
    auto low = lowlink(g);
    assert(!low.is_bridge[0] && !low.is_bridge[1] && low.is_bridge[2]);
    auto forest = kruskal_forest(g);
    assert(forest.components == 2 && forest.edge_ids.size() == 3);
    auto dfs = dfs_forest(g, {0});
    assert(dfs.tout[0] - dfs.tin[0] == 4);
    DirectedGraph<int> dag(3);
    dag.add_edge(0, 2); dag.add_edge(1, 2);
    assert((topological_sort(dag, true).order == std::vector<int>{0, 1, 2}));
}
```
