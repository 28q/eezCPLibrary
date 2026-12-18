---
title: 単純多角形の内部から見える領域の境界
documentation_of: ../../daily/geometry/SimplePolygonVisibility.hpp
---

## 問題

穴のない単純多角形と内部の視点 $q$ に対して、$q$ から多角形の外に出ずに線分を引ける領域の境界を求める。
面積を持たない針状の部分は除く（可視領域の内部の閉包を返す）。

## API

- `eez::daily::simple_polygon_visibility(polygon,eye)`：整数頂点を周回順に渡す。時計回り・反時計回りとも可。終端に始点を繰り返さない。単純性は前提で検査しない。
- 視点が境界上・外部にある場合、または頂点3個未満なら `std::nullopt`。ただし、その場合も座標範囲を先に検査する。
- `boundary` は反時計回りの循環頂点列。`origin` は視点。各 `VisibilityRayHit` の正確な座標は $q+\mathrm{direction}\cdot\mathrm{numerator}/\mathrm{denominator}$。 比 `numerator/denominator` は正の分母を持つ既約分数。`edge` はその点の乗る入力辺の始点の 0-indexed 番号（最後の辺は末尾から先頭）。共線な中間頂点を含み得る。
- `approximate_point(i)` と `approximate_area()` は `long double` の近似値。`approximate_point(i)` は境界列での 0-indexed 添字を取り、範囲外は `std::out_of_range`。入力の各座標は $[-5\times10^8,5\times10^8]$。範囲外は `invalid_argument`。

~~~cpp
#include "daily/geometry/SimplePolygonVisibility.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint square[]{ {0,0},{4,0},{4,4},{0,4} };
    const auto v=simple_polygon_visibility(square,{2,1});
    assert(v && v->boundary.size()==4 && v->approximate_area()==16);
}
~~~

## 計算量

視点から各頂点への方向を偏角順に走査する。
隣り合う方向の間では、レイと交わる辺の距離順序は変わらない。
最前面の辺と区間両端のレイとの交点を頂点にする。

頂点数 $N$ に対して時間 $O(N\log(N+1))$、領域 $O(N)$。近似面積の計算は出力頂点数に線形。

参考：[CGAL 2D Visibility の可視領域と正則化の定義](https://doc.cgal.org/latest/Visibility_2/)。
