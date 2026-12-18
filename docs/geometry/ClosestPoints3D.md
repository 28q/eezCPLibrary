---
title: 3次元の線分同士・点と三角形の最近点
documentation_of: ../../daily/geometry/ClosestPoints3D.hpp
---

## 問題

3次元空間の2本の閉線分、または点と閉三角形に対して、最短距離と、その距離を達成する点を数値近似で求める。

## API

- `eez::daily::geo3d::closest_segment_pair(a,b,c,d,angular_eps)`：線分 $[a,b]$ と $[c,d]$ の最近点 `first,second`、パラメータ `t,u`、最短距離 `distance` を返す。最近点は $a+t(b-a),c+u(d-c)$。$t,u\in[0,1]$。
- `eez::daily::geo3d::closest_point_on_triangle(p,a,b,c,angular_eps)`：三角形の面上の最近点 `point`、入力頂点 $a,b,c$ 順の重心座標 `barycentric`、最短距離 `distance` を返す。
- 点への退化や共線三角形に対応。複数の最近点があれば1つを返す。座標は有限値で、差・内積などの途中計算が `long double` に収まること。
- 近い平行・共線を判定する `angular_eps` は $[0,1)$。2方向の角度の正弦がこの値以下なら境界候補のみを使う。既定は `axis_eps`。しきい値で内点を省いた場合、実際には交差していても正の距離を返したり、真の最近点を返さなかったりする。厳密な交差判定には使わない。座標が非有限、または `angular_eps` が範囲外・非有限なら `std::invalid_argument`。

~~~cpp
#include "daily/geometry/ClosestPoints3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto a = closest_segment_pair({0,0,0},{2,0,0},{1,-1,3},{1,1,3});
    assert(a.t==0.5L && a.u==0.5L && a.distance==3);
    const auto p = closest_point_on_triangle({1,1,2},{0,0,0},{4,0,0},{0,4,0});
    assert(p.distance==2);
}
~~~

## 計算量

時間・領域ともに $O(1)$。境界への射影と、両方が内部にある場合の停留点を比較する。
