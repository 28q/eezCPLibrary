---
title: 静的な長方形の最小値・冪等集約
documentation_of: ../../daily/data-structure/RectangleSparseTable.hpp
---

固定された縦 $H$・横 $W$ の格子に対し、指定した半開長方形の集約を求める。演算は最小値などの結合的・可換・冪等なものとする。

## API

- `RectangleSparseTable<T,Op>(grid,op)`：行列の全行は同じ幅でなければならない。幅が異なれば `std::invalid_argument`。行が 0 本なら幅も 0。
- `fold(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ の集約を返す。境界は「行、列、行、列」の順で、範囲内の空長方形は `std::nullopt`。
  逆順や範囲外の境界は `std::out_of_range`（空かどうかの判定より先に検査する）。
- `height()` / `width()`：格子の大きさ。

演算は結合的・可換・冪等で、単位元は不要。最小値・最大値・ビット OR などに使えるが、和には使えない。
各値のコピーと演算の費用は各 $O(1)$ とする。

## 計算量

$H,W>0$ なら前計算・領域 $O(HW\log(H+1)\log(W+1))$、照会 $O(1)$。
$W=0$ なら表は作らず、入力行の幅確認に $O(1+H)$ 時間を使う。
