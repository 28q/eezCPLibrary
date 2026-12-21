---
title: 3次元線分と閉三角形の厳密な共通部分
documentation_of: ../../daily/geometry/SegmentTriangleSection3D.hpp
---

## 問題

3次元の閉線分 $[p,q]$ と閉三角形 $abc$ に対して、点 $p+t(q-p)$ が三角形に含まれる $t$ の範囲を求める。

## API

- `eez::daily::geo3d::segment_triangle_section_3d(p,q,a,b,c)`：座標は `IntegerPoint3D{x,y,z}`、5点の各成分の絶対値は $500000$ 以下。いずれかが超過すれば `std::out_of_range`。
- 共通部分がなければ `std::nullopt`。あれば `std::optional<SegmentTriangleInterval3D>` の `first,last` が $[0,1]$ 内の閉区間を表す。有限端点は非負の分子・正の分母の既約分数。`first=last` なら接点のみで、空の結果とは違う。
- 同一平面上で重なる場合、辺や頂点での接触、三角形が線分・点に退化する場合にも対応。
- 入力線分が点なら、その点が含まれる場合のパラメータ区間は $[0,1]$。入力の線分を逆向きにするとパラメータ区間が $[1-\mathrm{last},1-\mathrm{first}]$ になる。交点座標は返さない。判定は整数のみ。

~~~cpp
#include "daily/geometry/SegmentTriangleSection3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto h=segment_triangle_section_3d({1,1,-2},{1,1,2},{0,0,0},{4,0,0},{0,4,0});
    assert(h && h->first.numerator==1 && h->first.denominator==2);
}
~~~

## 計算量

制約が一定個数なので領域は $O(1)$。座標上限を $B$ として、分数の最大公約数・比較を含む時間は $O(\log B)$（$B\le1$ では定数）。

線分のパラメータを三角形の面方程式と3辺の内側条件で絞る。分数の比較に積を使わず、商と余りを使う。
