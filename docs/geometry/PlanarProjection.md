---
title: 直線・線分への射影と距離
documentation_of: ../../daily/geometry/PlanarProjection.hpp
---

点と無限直線・閉線分に対して最近点と距離を求める。無限直線の場合は、その直線について対称な点も求める。

## API

名前空間は `eez::daily::planar`。 `Point` は `std::complex<long double>` の別名。

- `project_line(p,a,b)`, `distance_line(p,a,b)`：点 $p$ と $a,b$ を通る無限直線の最近点・距離。
- `reflect_line(p,a,b)`：同じ無限直線に関する $p$ の鏡映点。射影点を $q$ として $2q-p$ を返す。線分に対する鏡映は提供しない。
- `project_segment(p,a,b)`, `distance_segment(p,a,b)`：閉線分 $[a,b]$ を対象とした最近点・距離。$a=b$ は点として扱う。無限直線上の射影が端点の外側なら、線分では近い方の端点を返す。
- `dot(a,b)`・`cross(a,b)` はベクトルの内積・符号付き2次元外積。`unit_vector(a)` は長さで割った単位方向。

時間・空間は各操作 $O(1)$。直線の端点が一致するか、単位方向に長さ0のベクトルを渡すと `invalid_argument`。
入力の座標と計算の途中値は `long double` の有限範囲を想定する。非有限値の検査や、厳密な幾何判定は行わない。

## 使用例

~~~cpp
#include "daily/geometry/PlanarProjection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const Point p(3, 4), a(0, 0), b(1, 0);
    assert(project_line(p, a, b) == Point(3, 0));
    assert(project_segment(p, a, b) == b);
    assert(reflect_line(p, a, b) == Point(3, -4));
}
~~~
