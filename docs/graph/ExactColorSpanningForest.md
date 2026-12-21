---
title: 指定色の辺数がちょうど K の最小全域森 (ExactColorSpanningForest)
documentation_of: ../../daily/graph/ExactColorSpanningForest.hpp
---

重み付き無向グラフ、各辺が指定色かどうか、整数 $K$ が与えられる。元の各連結成分を張り、指定色の辺をちょうど $K$ 本含む全域森の最小重みと辺集合を求める。

## 問題例

二種類の道路があるグラフで、指定された種類をちょうど $K$ 本使い、各連結成分を接続する費用の総和を最小化する。

## API

- `minimum_exact_color_spanning_forest(n,edges,k)`: `ColoredSpanningEdge{u,v,weight,marked}` に対し、`marked` が真の辺をちょうど `k` 本含む最適解を返す。
- 可能なら元の辺重みの和 `cost` と、採用した辺の $0$ 始まりの入力 ID を列挙した `edge_ids` を返す。ID は昇順とは限らない。実現不可能なら `nullopt`。元の各連結成分を内部で連結にするので、孤立頂点を含む非連結入力も可。
- 重みは符号付き 32 ビット。自己ループは選ばず、多重辺は異なる候補として扱う。
頂点は $0$ 始まり。頂点数や $K$ が負、または辺の端点が範囲外なら例外。

## 計算量

時間 $O(M\log(M+2)+(N+M\alpha(N))\log(W+2))$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は辺数、$W$ は自己ループを除いた辺の重みの最大と最小の差。自己ループ以外の辺がなければ、入力を検査するだけなので時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。二色を別々に整列し、料金を変えるたびに二つの列を併合します。 C++20、AVX2 不要です。

指定色への追加料金を二分探索する。修正後の重みが同じ辺は一つのグループとして扱い、最小重みを保ったままグループ内の指定色本数を調整する。

```cpp
#include "daily/graph/ExactColorSpanningForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<ColoredSpanningEdge> edges{ {0,1,1,true}, {1,2,2,true}, {0,2,4,false} };
        const auto a = minimum_exact_color_spanning_forest(3,edges,1);
        assert(a && a->cost == 5);
        assert(!minimum_exact_color_spanning_forest(3,edges,0));
}
```
