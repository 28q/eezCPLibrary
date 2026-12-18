---
title: 穴のある多角形の面積・重心・二次モーメント
documentation_of: ../../daily/geometry/PolygonMassProperties.hpp
---

## 問題

単純多角形の外周と穴に対して、面積、面積重心、重心を原点とする二次の面積モーメントを求める。

## API

- `eez::daily::planar::polygon_mass_properties(outer, holes={})`：各輪郭は `planar::Point` の列で、向きは任意。穴は外周の内部にあり、互いに交差や包含をしないものとする。幾何的な妥当性は検査しない。
- `area,centroid` は面積と重心。重心を $(c_x,c_y)$ として `xx,xy,yy` はそれぞれ $(x-c_x)^2$、$(x-c_x)(y-c_y)$、$(y-c_y)^2$ の面積積分。共分散が必要なら面積で割る。
- 座標は有限かつ絶対値 $10^{12}$ 以下。頂点数3未満、計算上の面積が0の輪郭、正の面積にならない領域は例外。
- `long double` による近似。外周と穴の面積がほぼ打ち消し合う場合や、ほぼ退化した輪郭の高い相対精度は保証しない。

~~~cpp
#include "daily/geometry/PolygonMassProperties.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const Point outer[] = { {0,0}, {4,0}, {4,2}, {0,2} };
    const auto r=polygon_mass_properties(outer);
    assert(r.area==8 && r.centroid==Point(2,1) && r.xy==0);
}
~~~

## 計算量

外周と穴の総頂点数 $N$ に対し時間 $O(N)$、追加領域 $O(1)$。

各辺と共通の原点が作る符号付き三角形の積分を合計する。第1走査で重心を求め、第2走査では重心を原点として二次モーメントを計算する。
