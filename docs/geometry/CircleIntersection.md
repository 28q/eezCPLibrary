---
title: 円・直線および二円の交点
documentation_of: ../../daily/geometry/CircleIntersection.hpp
---

円と直線、または2つの円に対して、交点の個数と座標を近似計算で求める。

## API

- 名前空間は `eez::daily`。点 `RealPoint{x,y}` と円 `Circle{center,radius}` の数値型は `long double`。
- `intersect_circle_line(c,a,b,eps)`：異なる2点 $a,b$ を通る無限直線と円周の交点。端点が同じなら `invalid_argument`。
- `intersect_circles(a,b,eps)`：2つの円周の交点。半径0は点として扱う。同心の場合、半径が異なれば交点なし、同じ正半径なら全円周、同じ半径0なら中心1点。
- 結果は `count`（`none`、`one`、`two`、`coincident`）と `points`。1点なら `points[0]`、2点なら両方が有効。`none`・`coincident` のときは座標を使用しない。

時間・空間は各操作 $O(1)$。座標には有限値（絶対値 $10^{12}$ 以下を想定）を渡す。半径と `eps` が負または非有限なら `invalid_argument`。
接するかの判定は距離・半径に対する相対許容値 `eps`（既定 $64$ 機械イプシロン）を用いる。相対許容値の範囲では「接する」とみなし、厳密な交点数や座標は保証しない。`eps=0` でも浮動小数点の丸めは残る。

## 使用例

~~~cpp
#include "daily/geometry/CircleIntersection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const Circle circle{ {0, 0}, 1};
    const auto hit = intersect_circle_line(circle, {2, 0}, {3, 0});
    assert(hit.count == IntersectionCount::two);
    assert(hit.points[0].x == -1 && hit.points[1].x == 1);
}
~~~
