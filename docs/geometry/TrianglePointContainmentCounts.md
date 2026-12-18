---
title: 指定点を含む三角形の内外・境界別数え上げ
documentation_of: ../../daily/geometry/TrianglePointContainmentCounts.hpp
---

## 問題

整数座標の点列と指定点 $q$ に対して、相異なる3つの入力番号を選ぶ。
選んだ点の凸包について、$q$ が内部・境界上・外部になる三点組をそれぞれ数える。
同じ座標の入力は区別し、退化した線分や点に $q$ が乗る場合は境界とする。

## API

- `eez::daily::triangle_point_containment_counts(points,q)`：`IntPoint` の列と指定点を渡す。返値は `interior`、`boundary`、`outside` の3つの `uint64_t`。
- 順序は区別しない。指定点と同じ座標の点を含む三点組は境界に数える。
- 指定点 $q$ を含む各座標は $[-10^9,10^9]$。範囲外なら `invalid_argument`。点数が $4\,800\,000$ を超えると `length_error`。

~~~cpp
#include "daily/geometry/TrianglePointContainmentCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {-2,-1}, {2,-1}, {0,3}, {0,0} };
    const auto count = triangle_point_containment_counts(p, {0,0});
    assert(count.interior == 1 && count.boundary == 3 && count.outside == 0);
}
~~~

## 計算量

指定点を始点とする方向を偏角順に並べる。3点の方向が開半円に収まると外部、閉半円にも収まらなければ内部。
どちらでもない組は境界（たとえば、$q$ を挟む退化線分）。$q$ と同じ座標を選んだ組は方向を持たないので別扱い。
2つの反対方向にだけ乗る組は閉半円の数え上げで2度現れるため補正する。

点数 $N$ に対して時間 $O(N\log(N+1))$、追加空間 $O(N)$。
