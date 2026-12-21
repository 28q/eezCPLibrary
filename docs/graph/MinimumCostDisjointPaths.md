---
title: 指定本数の辺素・内部頂点素パスの最小費用 (MinimumCostDisjointPaths)
documentation_of: ../../daily/graph/MinimumCostDisjointPaths.hpp
---

非負費用付きの有向多重グラフと始点・終点・必要本数 $K$ が与えられる。辺または内部頂点を共用しない $K$ 本のパスの最小総費用を求める。

## 問題例

道路や中継場所が故障しても経路を分けられるよう、互いに共用しない配送ルートを指定本数用意し、総費用を最小にする。

## API

- `minimum_cost_disjoint_paths(n,arcs,source,target,count,mode)`。入力辺は `CostedDisjointArc{from,to,cost}`。
- `PathDisjointness::edge` が既定。内部頂点も共用しない場合は `internal_vertex`。どちらでも入力辺一つは高々一回しか使わない。
- 成功時は `cost` と `paths` を返す。各パスは順序付きの `vertices`・`edge_ids`。指定本数が不可能なら `nullopt`。
- 始点と終点は異なる頂点。必要本数 0 は、入力全体を検査してから費用 0 の空列を返す。平行な直通辺を別のパスに使える。
- 費用は非負。自己ループ・始点への辺・終点からの辺はパスには使わないが、**入力辺すべて**の費用を検査し、総和が `INT64_MAX / 8` を超えると `std::overflow_error`。

## 計算量

本数 $1\le K\le M$ で、時間 $O(K(N+M)\log(N+M))$、領域 $O(N+M)$。$K=0$ または $K>M$ なら、フローグラフを構築せず辺の検査だけを $O(M)$ 時間・$O(1)$ 領域で行う。この検査は辺がなければ定数時間。
$N,M$ は頂点数・辺数、$K$ は指定本数。費用をすべて 1 とする辺素モードは [CSES: Distinct Routes II](https://cses.fi/problemset/task/2130) に対応します。 C++20、AVX2 不要です。

辺容量 1 の最小費用流を必要本数だけ流し、正の流量を持つ入力辺を単純パスへ分解する。内部頂点を共用しないときは、頂点を容量 1 の入出力に分ける。

```cpp
#include "daily/graph/MinimumCostDisjointPaths.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<CostedDisjointArc> arcs{ {0, 1, 2}, {1, 3, 3}, {0, 2, 4}, {2, 3, 1}, {0, 3, 10} };
    const auto answer = minimum_cost_disjoint_paths(4, arcs, 0, 3, 2);
    assert(answer && answer->cost == 10 && answer->paths.size() == 2);
}
```
