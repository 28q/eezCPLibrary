---
title: 個数上限付き最小頂点被覆 (SmallBudgetVertexCover)
documentation_of: ../../daily/graph/SmallBudgetVertexCover.hpp
---

無向グラフと頂点数の上限が与えられる。全ての辺の少なくとも一方の端点を含む、上限以下で要素数が最小の頂点集合を求める。

## 問題例

辺で表される各ペアについて、少なくとも片方を選ぶ。グラフ全体の頂点数ではなく、選ぶ頂点数の上限が小さい場合に使う。

## API

- `minimum_vertex_cover_with_budget(n,edges,budget)`: 可能なら最小頂点被覆を昇順の頂点 ID で返し、不可能なら `nullopt`。
- 自己ループはその頂点の選択を要求する。同じ端点の辺はまとめる。頂点ごとの重みは扱わない。
- 負の頂点数・上限は `std::invalid_argument`。`min(n,budget)` が 64 を超えると `std::length_error`（被覆があるかの判定は行わない）。範囲外の辺端点は `std::out_of_range`。指数時間なので、実用上は上限が小さい場合向け。

## 計算量

時間 $O((N+M)\varphi^K\log(K+2))$、領域 $O(N+M+K^2)$。
$N$ は頂点数、$M$ は入力辺数、$K$ は有効上限、$\varphi=(1+\sqrt5)/2$。二分探索で可能な最小上限を求めます。 C++20、AVX2 不要です。

残り予算を超える次数の頂点は必須。次数 1 の頂点があれば、その隣接頂点を選べる。それ以外は、一つの頂点を選ぶ場合とその隣接頂点を全て選ぶ場合に分ける。

```cpp
#include "daily/graph/SmallBudgetVertexCover.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,0}, {2,3} };
        const auto a = minimum_vertex_cover_with_budget(4,edges,2);
        assert(a && a->size() == 2);
        assert(!minimum_vertex_cover_with_budget(4,edges,1));
}
```
