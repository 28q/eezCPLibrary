---
title: カクタスグラフの最大重み独立集合 (CactusIndependentSet)
documentation_of: ../../daily/graph/CactusIndependentSet.hpp
---

各頂点に重みが付いたカクタスグラフが与えられる。辺で隣接する二頂点を同時に選ばず、指定した頂点の採用・不採用条件を満たす集合の最大重みを求める。

## 問題例

木に、辺を共有しない閉路が加わったグラフから、互いに隣接しない地点を選ぶ。一部の地点は最初から採用または不採用が指定されている。

## API

- `maximum_cactus_independent_set(weights,edges,pins={})`: 符号付き頂点重みと無向辺、頂点ごとの条件を渡す。条件は `-1` が自由、`0` が不採用、`1` が採用。配列が空なら全頂点自由。空でない条件列は頂点数と同じ長さが必要で、不正な長さ・条件値は `std::invalid_argument`。
- 解があれば `weight` と選んだ `vertices`、条件が両立しなければ `nullopt`。非連結な入力と空集合を許す。負の重みでも採用指定された頂点を除外できない。頂点列の昇順や同重みの解の選び方は保証しない。
- 自己ループの頂点は選べない。平行二辺は長さ 2 の閉路として扱う。自己ループを持つ頂点の採用指定は条件不成立。自己ループを取り除いたグラフがカクタスでなければ `std::invalid_argument`。辺の端点が範囲外なら `std::out_of_range`。
- 選ばない頂点を含め、重みの絶対値の合計は `LLONG_MAX` 以下。超過は `std::overflow_error`。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は入力辺数。 C++20、AVX2 不要です。

二重連結成分は橋一本または一つの閉路になる。ブロック木の関節点を選ぶかどうかの二状態を持ち、閉路の内部をパス DP で処理する。

```cpp
#include "daily/graph/CactusIndependentSet.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> values{8,3,4,5};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,0}, {2,3} };
        const auto a = maximum_cactus_independent_set(values,edges);
        assert(a && a->weight == 13);
}
```
