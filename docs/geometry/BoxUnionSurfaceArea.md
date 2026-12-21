---
title: 軸平行な3次元直方体の和集合の表面積
documentation_of: ../../daily/geometry/BoxUnionSurfaceArea.hpp
---

## 問題

軸平行な直方体の列に対して、和集合の表面積を求める。内部の空洞に面する境界も数え、隣接する箱の間の内部面は数えない。

## API

- `box_union_surface_area(boxes)`：`AxisAlignedBox3{xl,xr,yl,yr,zl,zr}` の列を渡す。表面積を符号なし64ビットで返す。
- 各座標は符号付き64ビット全域。長さ0の辺がある箱は無視し、残りが空なら $0$。ただし退化箱でも座標区間の逆転は `std::invalid_argument`。結果が符号なし64ビットに収まらない場合は `std::overflow_error`。
- 辺・頂点だけの接触は長さや面積を加減しない。重複した箱は表面を重複して数えない。

~~~cpp
#include "daily/geometry/BoxUnionSurfaceArea.hpp"
#include <cassert>
int main() {
    const eez::daily::AxisAlignedBox3 boxes[] = { {0,1,0,1,0,1}, {1,2,0,1,0,1} };
    assert(eez::daily::box_union_surface_area(boxes)==10);
}
~~~

## 計算量

入力数 $N$、正の体積を持つ箱の数 $B$ に対し、$B\ge2$ で時間 $O(N+B^2\log B)$、追加領域 $O(B)$。$B\le1$ なら入力の走査に $O(N)$ 時間、追加領域は定数（空入力も定数）。

各軸に直交する面について、その座標の直前と直後の断面のうち片方だけが覆う領域の面積を求める。各断面の計算では、区間木に両側の被覆長とその共通部分の長さを持つ。
