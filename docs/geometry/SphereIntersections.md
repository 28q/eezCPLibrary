---
title: 球面と直線・平面・別の球面の交差
documentation_of: ../../daily/geometry/SphereIntersections.hpp
---

3次元の球面と無限直線・平面・別の球面に対して、共通部分を点・円などに分類し、その幾何情報を求める。

## API

名前空間は `eez::daily::geo3d`。球面は `Sphere{center,radius}`。球の内部は含めない。半径0は中心1点。

- `intersect_sphere_line(s,line,eps)`：交差なし、1点、2点。無限直線との交差を調べる。`kind=point` は `points[0]`、`kind=two_points` は配列の両要素を使う。2点は直線の指定方向順。
- `intersect_sphere_plane(s,plane,eps)`：交差なし、1点、円。点や円の中心は `center`、円なら `normal,radius` も返す。
- `intersect_spheres(a,b,eps)`：交差なし、1点、円、同じ正半径の球面。円の法線は `a` から `b` への単位方向。同じ位置の半径0同士は1点。同心で半径が異なれば交差なし。
- `kind` は `SphereIntersectionKind`。点の座標または円の情報は、結果が該当する型のときだけ使う。`none` と `coincident` では幾何情報のフィールドを使用しない。

各操作は時間・領域 $O(1)$。座標は有限で、途中値も `long double` の範囲に収まること。非有限・負の半径や許容値、長さ0または非有限の方向・法線には `invalid_argument`。
`eps` は長さ単位で既定0。特にほぼ接する場合は近似判定で、接点の代表は誤差を含む。許容値によって接すると分類したとき、その代表点が元の球面上に厳密に乗るとは限らない。

## 適用例

「球状の物体を平面で切った断面円や、2球面が交わる円の半径を求める」。

## 使用例

~~~cpp
#include "daily/geometry/SphereIntersections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const Sphere s{ {0, 0, 0}, 5};
    const auto cut = intersect_sphere_plane(s, { {0, 0, 3}, {0, 0, 2}});
    assert(cut.kind == SphereIntersectionKind::circle && cut.radius == 4);
    assert(cut.center.z == 3 && cut.normal.z == 1);
}
~~~
