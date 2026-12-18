---
title: 3次元の外積・体積と平面の交差
documentation_of: ../../daily/geometry/Geometry3D.hpp
---

3次元の点・ベクトルに対して外積と符号付き体積を求める。また、平面と直線・閉線分・別の平面との共通部分を求める。

## API

名前空間は `eez::daily::geo3d`、`Vec{x,y,z}` は `long double`。

- `dot`, `cross`, `norm`：内積、外積、長さ。 `volume_six(a,b,c,d)`：四面体の符号付き体積の6倍。すなわち $((b-a)\times(c-a))\cdot(d-a)$。
- `intersect_line_plane(Line{point,direction}, Plane{point,normal}, distance_eps, angular_eps)`：直線と平面の交差。交点が一つなら `point` と `parameter` を返す。後者は、与えた方向 $d$ を単位化する前の式 $p+td$ における $t$。
- `intersect_segment_plane(a,b,plane,distance_eps)`：閉線分の平面との交差。交点が一つなら $a+t(b-a)$ の座標と $0\le t\le1$。$a=b$ の場合は点として扱い、平面上なら `unique` で $t=0$。
- `intersect_planes(a,b,distance_eps,angular_eps)`：2平面の交線。`unique` の場合、結果の `line.direction` は単位ベクトル。
- 結果の `kind` は `none`（交差なし）、`unique`（1点または1本の直線）、`contained`（直線・線分が平面内、あるいは平面同士が一致と判定）。座標・パラメータ・交線を使用できるのは `unique` の場合だけ。

各操作は $O(1)$ 時間・空間。座標と途中の計算値が `long double` の有限範囲に収まる入力を使う。長さ0または非有限の法線・直線方向や不正な許容値には `invalid_argument`。

`distance_eps` は非負の有限値で、既定0の長さ許容値。`angular_eps` は $[0,1)$ で、既定は `axis_eps`（機械イプシロンの64倍）。単位方向と単位法線の内積の絶対値、または2つの単位法線の外積の長さに対する閾値であり、ラジアン単位の角度ではない。誤差域での厳密判定は保証しない。

## 使用例

~~~cpp
#include "daily/geometry/Geometry3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto hit = intersect_line_plane({ {0, 0, 0}, {0, 0, 2}}, { {0, 0, 3}, {0, 0, 5}});
    assert(hit.kind == Hit::unique && hit.point.z == 3 && hit.parameter == 1.5L);
}
~~~
