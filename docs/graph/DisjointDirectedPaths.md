---
title: 辺素・内部頂点素な有向パスの最大集合
documentation_of: ../../daily/graph/DisjointDirectedPaths.hpp
---

有向多重グラフと異なる二つの端点に対し、始点から終点への互いに辺素または内部頂点素なパスを最大本数求める。

頂点と辺番号は 0 始まり。平行辺は別の辺として扱い、各パスは単純。自己ループ・始点に入る辺・終点から出る辺は端点を検査した上で候補から除く。内部頂点素の定義だけでは同じ直通辺を重ねても内部頂点を共有しないが、
ここでは各入力辺は高々一度使用する。異なる平行直通辺はそれぞれ独立したパスになる。

## 問題例

同じ道路や中継地点を共用しない配送経路を最大本数求め、全経路を止める最小資源の集合も求める。

## API

`maximum_disjoint_directed_paths(n, edges, source, target, mode)`。既定の `PathDisjointness::edge` では辺素、`internal_vertex` では内部頂点素を求める。
- `paths`: 各パスの `vertices` と入力辺番号 `edge_ids`。
- `cut_vertices, cut_edges`: 両方の列を合わせると、全経路を遮断する最小資源カット。要素数の合計はパス本数に等しい。
  辺素モードでは辺だけを返す。内部頂点素モードでは始点・終点を除く頂点と辺を混ぜて返せる。
  直通辺は内部頂点を持たないので、カットに辺として必ず入る。ほかの辺が返ることもある。
- 経路がなければパスもカットも空。範囲外の始点・終点・入力辺端点は `std::out_of_range`。頂点数が負、または始点と終点が同じなら `std::invalid_argument`。内部頂点素モードでは分割後の頂点数が `INT_MAX` 以下であること。

## 計算量

時間 $O(N^2(N+M))$（Dinic 法の一般上界）、領域 $O(N+M)$。単位容量で最大流を解き、正の流量の辺を単純パスに分解する。カットと証拠パスの抽出は合計 $O(N+M)$（各使用辺は高々一度たどり、復元したパスの総辺数も $M$ 以下）。内部頂点に容量を持たせる場合は頂点を入出力に分割する。

```cpp
#include "daily/graph/DisjointDirectedPaths.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{0,2} };
    auto a=eez::daily::maximum_disjoint_directed_paths(3,e,0,2);
    return !(a.paths.size()==2 && a.cut_edges.size()==2);
}
```
