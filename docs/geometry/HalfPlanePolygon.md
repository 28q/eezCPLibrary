---
title: 整数半平面と箱の共通部分の頂点列
documentation_of: ../../daily/geometry/HalfPlanePolygon.hpp
---

整数係数の閉半平面の列と軸平行長方形に対して、共通部分が正の面積を持つなら、その凸多角形の頂点列を厳密な有理数で求める。

## API

- `eez::daily::half_plane_polygon(HalfPlaneBox{xl,xr,yl,yr}, bounds)`：
  反時計回りの頂点列。始点を末尾には繰り返さない。空集合・点・線分は、いずれも空の頂点列として返す。
- `HalfPlaneBound{a,b,c}` は $ax+by\le c$。等号を許す。`bounds` が空なら箱そのものを返す。
- `HalfPlaneVertex{x,y,denominator}` の座標は $(x/d,y/d)$。ここで $d$ は正の `denominator` で、3整数の共通因子は約分済み。

箱の境界・全係数の絶対値は $10^6$ 以下。箱には $x_l<x_r$ と $y_l<y_r$ が必要で、法線 $(a,b)$ は非零。
いずれかの条件を破ると `invalid_argument`。

## 計算量

半平面の数を $N$ とすると、時間 $O(N\log(N+1))$、追加領域 $O(N)$。半平面の指定がなければ定数時間・空間。
方向順に並べた半平面から有効な辺を両端キューで選ぶ。

## 使用例

箱 $[0,2]\times[0,2]$ を $x+y\le 1$ で切ると、3頂点の三角形になる。

~~~cpp
#include "daily/geometry/HalfPlanePolygon.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::array<HalfPlaneBound, 1> half_planes{HalfPlaneBound{1, 1, 1}};
    const auto triangle = half_plane_polygon({0, 2, 0, 2}, half_planes);
    assert(triangle.size() == 3);
}
~~~
