---
title: 森の最大連結部分木（重み和最大・必須頂点／辺付き）
documentation_of: ../../daily/tree/MaximumWeightConnectedSubtree.hpp
---

符号付きの頂点重みと辺重みを持つ森に対し、空でない連結部分木の最大重み和、および各頂点・辺を必須とした最大重み和を求める。

## 問題例

正負頂点・辺重みを持つ森から重み和最大の非空連結部分木を求める。特定の頂点または辺を必須とした場合の最適値も得られる。

## API

- `MaximumWeightConnectedSubtree(vertex_scores,edges)`: 無向森を入力する。`ConnectedSubtreeEdge{u,v,score}` は辺の得点。
- `maximum()` は空でない連結部分木の最大得点（空の森なら `nullopt`）。`through_vertex(v)`、`through_edge(id)` は指定要素を必須とした最大得点。
- `recover_maximum()`、`recover_vertex(v)`、`recover_edge(id)` は対応する `score,vertices,edge_ids` を返す。辺 ID は $0$ 始まりの入力番号で、結果の並びは昇順とは限らない。累積寄与が 0 の任意の枝は省くが、必須指定した辺は得点に関係なく含む。空の森の `recover_maximum()` は `nullopt`。
- 負の得点も使える。頂点・辺すべての得点の絶対値の合計は `LLONG_MAX` 以下（超過は `std::overflow_error`）。閉路を持つ入力（自己ループ・平行辺を含む）、範囲外の頂点や辺 ID は例外。

## 計算量

構築 $O(N)$、得点取得 $O(1)$、復元 $O(S)$、領域 $O(N)$。
$N$ は頂点数、$S$ は復元する部分木の頂点数。閉路のない無向森に限ります。 C++20、AVX2 不要です。

辺の両側から得られる、接続点を含む最大得点を全方位 DP で求める。指定した部分から正の寄与を持つ枝だけをたどれば最適解の一例を復元できる。

```cpp
#include "daily/tree/MaximumWeightConnectedSubtree.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> values{3,-1,4,5};
        const std::vector<ConnectedSubtreeEdge> edges{ {0,1,0}, {1,2,-1}, {1,3,-10} };
        const MaximumWeightConnectedSubtree x(values,edges);
        assert(x.maximum() == 5 && x.through_vertex(1) == 5 && x.through_edge(2) == 0);
}
```
