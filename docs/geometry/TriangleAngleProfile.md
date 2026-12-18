---
title: 鋭角・直角・鈍角三角形の個数
documentation_of: ../../daily/geometry/TriangleAngleProfile.hpp
---

## 問題

相異なる平面上の整数点に対して、3点を選ぶ組を鋭角、直角、鈍角、同一直線上の4種類に分類し、それぞれの個数を求める。

## API

- `triangle_angle_profile(points)`：`IntPoint` の列を渡す。`acute, right, obtuse, degenerate` が各分類の個数。
- 各座標は絶対値 $10^9$ 以下、点数は $2\cdot10^6$ 以下。点数超過は `std::length_error`、座標の範囲外は `std::out_of_range`、重複点は `std::invalid_argument`。
  有効な点列で点数が3未満ならすべて0。入力順は区別せず、4分類の合計は $\binom{N}{3}$。

~~~cpp
#include "daily/geometry/TriangleAngleProfile.hpp"
#include <cassert>
int main() {
    const eez::daily::IntPoint points[] = { {0,0}, {1,0}, {2,0}, {0,1}};
    const auto r = eez::daily::triangle_angle_profile(points);
    assert(r.acute == 0 && r.right == 2 && r.obtuse == 1 && r.degenerate == 1);
}
~~~

## 計算量

点数 $N$ に対し時間 $O(N^2\log N)$、追加領域 $O(N)$。

各点を中心に他の点を偏角順に並べ、2本の劣角が $90^\circ$、$(90^\circ,180^\circ)$、$180^\circ$ の組を数える。偏角の比較には整数の外積と内積を使う。直線上の3点は中央の点でだけ数える。
