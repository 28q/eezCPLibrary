---
title: 3次元の三角形と軸平行な直方体の共通部分
documentation_of: ../../daily/geometry/TriangleBoxSection3D.hpp
---

## 問題

整数座標の閉三角形と軸平行な閉直方体に対して、共通部分の極点を求める。
三角形・直方体の退化を許し、接触だけの場合も含む。

## API

- `eez::daily::geo3d::triangle_box_section_3d(a,b,c,low,high)`：三角形の3頂点と直方体の座標下限・上限を `IntegerPoint3D` で渡す。
- `vertices` は共通部分の極点。空・点・線分なら0・1・2点、面積のある多角形なら周回順（向き・先頭位置は未規定）。各座標は `numerator` の整数成分を共通の正の `denominator` で割った値。
- `meets_box_interior` は直方体の厳密な3次元内部と交わる場合に真。直方体が退化している場合は偽。
- 各座標は $[-500000,500000]$。範囲外または上下限が逆なら `invalid_argument`。

~~~cpp
#include "daily/geometry/TriangleBoxSection3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto section=triangle_box_section_3d(
        {0,0,0},{4,0,0},{0,4,0},{1,1,-1},{2,2,1});
    assert(section.vertices.size()==4 && section.meets_box_interior);
}
~~~

## 計算量

三角形上の点を重心座標の2変数で表し、直方体の6面と三角形の3辺を表す不等式を立てる。
2本の境界の交点から全制約を満たす点を列挙し、同じ境界に乗る極点どうしをつなぐ。

制約数は定数なので、時間・領域ともに $O(1)$。
