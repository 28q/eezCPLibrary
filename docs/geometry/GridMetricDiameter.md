---
title: マンハッタン・チェビシェフ距離の直径
documentation_of: ../../daily/geometry/GridMetricDiameter.hpp
---

整数座標の点列と距離の種類に対して、マンハッタン距離またはチェビシェフ距離が最大となる添字の組と距離を求める。

## API

- `eez::daily::grid_metric_diameter(points,metric)`：`IntPoint` の列を渡す。座標差を $dx,dy$ として、`GridMetric::manhattan`（既定）は $$\lvert dx\rvert+\lvert dy\rvert$$、`GridMetric::chebyshev` は $$\max(\lvert dx\rvert,\lvert dy\rvert)$$。
- 結果は昇順の0始まり入力番号 `first,second` と距離 `distance`。同距離なら番号対が辞書順最小のものを返す。
- 空なら `std::nullopt`、1点なら番号対 $(0,0)$ と距離 $0$。2点以上では異なる入力番号を返す。座標がすべて同じなら $(0,1)$ と距離0。

各座標は $[-10^9,10^9]$ とし、範囲は検査しない。点数 $N>0$ に対し $O(N)$ 時間・$O(1)$ 追加領域。格子全体を作らず、マンハッタン距離なら $x+y,x-y$、チェビシェフ距離なら $x,y$ ごとの最大値と最小値の差を比較する。

## 使用例

~~~cpp
#include "daily/geometry/GridMetricDiameter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0, 0}, {2, 2}, {3, 0}};
    const auto manhattan = grid_metric_diameter(p);
    const auto chebyshev = grid_metric_diameter(p, GridMetric::chebyshev);
    assert(manhattan->first == 0 && manhattan->second == 1 && manhattan->distance == 4);
    assert(chebyshev->first == 0 && chebyshev->second == 2 && chebyshev->distance == 3);
}
~~~
