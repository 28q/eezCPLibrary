---
title: 辺 ID と重みを一元管理するグラフテンプレート
documentation_of: ../../daily/graph/Graph.hpp
---

重み付き・重みなし、有向・無向のグラフを同じ操作で構築する。
平行辺と自己ループを許し、入力順の辺 ID を経路復元や橋・最小全域森の結果と共有する。

## 最初に使うもの

- `Graph<Cost = long long, Directed = false> g(n)`：頂点番号は `0..n-1`。
- `UndirectedGraph<Cost>` / `DirectedGraph<Cost>`：向きが分かる別名。
- `g.add_edge(u,v,w)`：辺を追加し、`0` 始まりの辺 ID を返す。省略した重みは `Cost{1}`。
- `g[v]`：`Arc{to,id}` の読み取り専用隣接リスト。重みは `g.cost(arc)`。
- `g.edge(id)` / `g.edges()`：`Edge{from,to,cost,id}` の読み取り専用参照。
- `g.set_cost(id,w)`：重みを一度だけ変更する。無向辺の両方向から同じ重みが見える。
- `g.size()` / `g.edge_count()`：頂点数・論理的な辺数。
- `g.add_vertex()`：末尾に孤立頂点を追加し、その番号を返す。
- `g.reserve_edges(m)`：辺本体の領域を予約する。隣接リストの領域は各頂点で確保する。

`Cost` は保存・コピー可能な重み型。以下の例では整数を使う。
重み付き最短路には数値型、64 ビットの既存実装への変換には整数型を使う。
`Graph.hpp` 単体にはアルゴリズムの依存を含めていない。

## 辺 ID と向き

有向辺 `u -> v` は `g[u]` に一度現れる。
無向辺は `g[u]` と `g[v]` に一度ずつ現れ、両者が同じ ID を持つ。
無向自己ループは同じ隣接リストに二度現れ、次数に 2 を加える。
`edges()` では無向辺も自己ループも一度だけ数える。平行辺は異なる ID を持つ。

辺の追加・頂点の追加では既存の ID は変わらない。
グラフを壊す変更を防ぐため、隣接リストや端点の直接書き換えは提供しない。
辺削除は提供しない。必要な頂点・辺で別のグラフを構築する。
参照・イテレータは対応する vector の再確保で無効になるため、追加操作をまたぐ用途には ID を保存する。
探索結果は計算時点の結果であり、重みを変えたら再計算する。

## 入力と変換

| API | 結果・条件 |
| --- | --- |
| `Graph<...>::read(in,n,m,weighted=false,base=1)` | `u v [w]` を m 辺読む。`base` は 0 または 1。重みなしでは全辺が 1。 |
| `g.endpoints()` | `vector<pair<int,int>>`。元の ID 順で辺を一度ずつ返す。 |
| `g.adjacency()` | `vector<vector<int>>`。無向辺は両方向。 |
| `g.weighted_adjacency()` | `vector<vector<pair<int,Cost>>>`。無向辺は両方向。 |
| `g.out_degrees()` / `g.in_degrees()` | `vector<size_t>`。無向の場合はどちらも通常の次数。 |
| `g.csr()` | 連続領域の隣接リストのスナップショット。`csr[v]` は `span<const Arc>`。 |
| `g.reversed()` | 有向辺を反転する。無向の場合はコピー。辺 ID を保存する。 |
| `g.as_undirected()` | 各辺をそれぞれ無向辺にする。辺 ID を保存する。 |
| `g.induced(vertices,edge_ids)` | 誘導部分グラフ。新頂点 i は `vertices[i]`、新辺 i は元の `edge_ids[i]`。 |

変換結果は独立したコピー。CSR は隣接情報だけを保存するため、重みは含まない。
元のグラフで重みを変更した後に `g.cost(csr[v][i])` を使うと、変更後の重みを読む。
`as_undirected()` は逆向きの辺もまとめない。たとえば `u -> v` と `v -> u` は無向の平行 2 辺になる。
誘導部分グラフの頂点リストは任意の順序でよいが、重複は許さない。辺は元の ID 順に採用する。

## エラーと計算量

負の頂点数・予約数・辺数、不正な入力オプション、誘導頂点の重複は `invalid_argument`。
範囲外の頂点・辺は `out_of_range`、入力不足や重みの読み取り失敗は `runtime_error`。
`int` の上限を超える頂点数・辺数の追加は `length_error`。
`read` が失敗しても部分的なグラフを返さない。入力ストリームの位置は戻さない。

頂点数 N、論理的な辺数 M とする。重みのコピー等を O(1) とした場合、
構築は O(N)、追加は償却 O(1)、重みの参照・変更は O(1)。記憶量は O(N+M)。
次数の取得は O(N+M)、各変換・CSR・誘導部分グラフは O(N+M)、追加領域も O(N+M)。
`endpoints()` は O(M)。`read` は入力処理を含め O(N+M)。

## 使用例

```cpp
#include "daily/graph/Graph.hpp"
#include <cassert>
#include <sstream>
using namespace eez::daily;
int main() {
    std::istringstream input("1 2 4\n2 3 7\n1 1 2\n");
    auto g = UndirectedGraph<>::read(input, 3, 3, true);
    g.set_cost(0, 5);
    assert(g.edge_count() == 3 && g.cost(g[1][0]) == 5);
    assert(g.out_degrees()[0] == 3); // 0--1 と自己ループの両方向。
    auto csr = g.csr();
    assert(csr[0].size() == 3);
    std::vector<int> old_edges;
    std::vector<int> vertices{2, 1};
    auto h = g.induced(vertices, old_edges);
    assert(h.edge_count() == 1 && old_edges[0] == 1);
    assert(h.edge(0).from == 1 && h.edge(0).to == 0);
}
```

探索は [GraphAlgorithms](https://28q.github.io/eezCPLibrary/daily/graph/GraphAlgorithms.hpp.html)、負辺・全点対最短路・フローへの接続は
[GraphAdapters](https://28q.github.io/eezCPLibrary/daily/graph/GraphAdapters.hpp.html) を使う。
