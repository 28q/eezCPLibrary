---
title: 重み順の上位 K 全域木 (KBestSpanningTrees)
documentation_of: ../../daily/graph/KBestSpanningTrees.hpp
---

重み付き無向グラフと整数 $K$ が与えられる。異なる入力辺集合を持つ全域木を、重みの非減少順で先頭から高々 $K$ 個求める。

## 問題例

代替設備を比較するため、総工費が小さい順に複数の異なる全域木を求める。

辺の採用・不採用制約で候補を重複なく分割し、各部分の最良木を Kruskal 法で求める。

## API

`k_best_spanning_trees(n, edges, k)`: `KruskalEdge{u,v,weight}` を受け取ります。
`RankedSpanningTree{weight, edges}` の `edges` は入力の添字を使う辺 ID の列で、列自体は添字の昇順ではありません。
同じ重みの順序は未規定。平行辺は別の辺で、自己ループは採用されません。
非連結または $K=0$ なら空。$K>0$ で頂点数 $0$ または $1$ の場合、重み $0$ の空集合を一つ返す。
端点は 0 始まりで、$K=0$ でも入力端点を検査する。
負重みを許します。列挙順の比較では広い整数で総和を保持するが、返す総和が一つでも `int64_t` の範囲外なら `std::overflow_error`。少数の代替木を列挙する用途を想定します。

## 計算量

時間 $O(M\log(M+2)+KN(M\alpha(N)+N+K+\log(KN+2)))$、領域 $O(M+KN(N+K))$。
頂点数を $N$、辺数を $M$ とします。$K=0$ の場合は、端点の検査だけを $O(M)$ 時間・$O(1)$ 追加領域で行います。この検査は辺がなければ定数時間。C++20、AVX2 不要です。

```cpp
#include "daily/graph/KBestSpanningTrees.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<KruskalEdge> edges{ {0, 1, 1}, {1, 2, 2}, {0, 2, 4} };
    const auto trees = k_best_spanning_trees(3, edges, 2);
    assert(trees[0].weight == 3 && trees[1].weight == 5);
}
```
