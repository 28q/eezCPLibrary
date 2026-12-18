---
title: 辺素・内部頂点素な有向パスの最大集合
documentation_of: ../../daily/graph/DisjointDirectedPaths.hpp
---

有向多重グラフと異なる二つの端点に対し、始点から終点への互いに辺素または内部頂点素なパスを最大本数求める。

頂点と辺番号は 0 始まり。平行辺は別の辺として扱い、各パスは単純である。内部頂点素の場合でも直通辺は辺番号が異なれば別のパスになる。

## 問題例

同じ道路や中継地点を共用しない配送経路を最大本数求め、全経路を止める最小資源の集合も求める。

## API

`maximum_disjoint_directed_paths(n, edges, source, target, mode)`。既定の `PathDisjointness::edge` では辺素、`internal_vertex` では内部頂点素を求める。
- `paths`: 各パスの `vertices` と入力辺番号 `edge_ids`。
- `cut_vertices, cut_edges`: 全てのパスを遮断する最小資源カット。内部頂点素の場合、直通辺などは頂点ではなく辺で取り除く。

## 計算量

時間 $O(N^2(N+M))$（Dinic 法の一般上界）、領域 $O(N+M)$。単位容量で最大流を解き、正の流量の辺を単純パスに分解する。内部頂点に容量を持たせる場合は頂点を入出力に分割する。

```cpp
#include "daily/graph/DisjointDirectedPaths.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{0,2} };
    auto a=eez::daily::maximum_disjoint_directed_paths(3,e,0,2);
    return !(a.paths.size()==2 && a.cut_edges.size()==2);
}
```
