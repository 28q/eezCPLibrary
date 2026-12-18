---
title: 球面多角形の符号付き面積と周長
documentation_of: ../../daily/geometry/SphericalPolygonMeasure.hpp
---

一つの開半球に入る単純な球面多角形の輪郭に対して、符号付き面積と短い大円弧をたどった周長を求める。

## API

- `eez::daily::spherical::spherical_polygon_measure(polygon,hemisphere)`：単位球での `signed_area_steradians`（ステラジアン）と `angular_perimeter`（ラジアン）を返す。
- 頂点は `geo3d::Vec` の有限非零ベクトルで、周回順。先頭へ戻る辺は自動追加される。
  `hemisphere` には開半球の中心方向を渡す。頂点とこの方向を正規化して内積を調べ、0以下なら `invalid_argument`。零方向や長さが非有限となる方向も不正。
- 単位球で測るので、半径 $R$ の球の面積・長さに直すにはそれぞれ $R^2,R$ を掛ける。

開半球内の単純な輪郭が対象で、凹形にも対応する。向きを反転すると符号付き面積の符号が変わるが、周長は同じ。自己交差の検査はせず、穴の入力には対応しない。
頂点0～2個では面積0。周長は0～1個なら0、2個なら短い大円弧の長さの2倍。
符号付き球面三角形へ分けて集計する。頂点数 $N$ に対して時間・領域 $O(N)$。値は丸め誤差を含む。

## 適用例

「地球上の緯度・経度で与えられた領域の面積と、大円航路に沿った境界の長さを求める」。

## 使用例

~~~cpp
#include "daily/geometry/SphericalPolygonMeasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::spherical;
    const Vec octant[]{ {1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    const auto measure = spherical_polygon_measure(octant, {1, 1, 1});
    const auto pi = std::acos(-1.0L);
    assert(std::abs(measure.signed_area_steradians - pi/2) < 1e-12L);
    assert(std::abs(measure.angular_perimeter - 3*pi/2) < 1e-12L);
}
~~~
