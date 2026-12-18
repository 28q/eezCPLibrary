---
title: 3次元線分と閉三角形の厳密な共通部分
documentation_of: ../../daily/geometry/SegmentTriangleSection3D.hpp
---

## 問題

3次元の閉線分 $[p,q]$ と閉三角形 $abc$ に対して、点 $p+t(q-p)$ が三角形に含まれる $t$ の範囲を求める。

## API

- `eez::daily::geo3d::segment_triangle_section_3d(p,q,a,b,c)`：座標は `IntegerPoint3D{x,y,z}`、各成分の絶対値は $500000$ 以下。
- 共通部分がなければ `nullopt`。あれば $[0,1]$ 内の閉区間 `first,last` を返す。各端点は `numerator/denominator` の既約分数。
- 同一平面上で重なる場合、辺や頂点での接触、三角形が線分・点に退化する場合にも対応。
- 入力線分が点なら、その点が含まれる場合のパラメータ区間は $[0,1]$。座標・端点判定は整数のみ。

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

制約が一定個数なので領域は $O(1)$。座標上限を $B$ として、分数の最大公約数・比較を含む時間は $O(\log(B+1))$。

線分のパラメータを三角形の面方程式と3辺の内側条件で絞る。分数の比較に積を使わず、商と余りを使う。
