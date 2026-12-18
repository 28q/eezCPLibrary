---
title: 静的な長方形の最小値・冪等集約
documentation_of: ../../daily/data-structure/RectangleSparseTable.hpp
---

固定された縦 $H$・横 $W$ の格子に対し、指定した半開長方形の集約を求める。演算は最小値などの結合的・可換・冪等なものとする。

## API

- `RectangleSparseTable<T,Op>(grid,op)`：長方形の行列から前計算する。
- `fold(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ の集約を返す。空なら `std::nullopt`。
- `height()` / `width()`：格子の大きさ。

演算は結合的・可換・冪等で、単位元は不要。最小値・最大値・ビット OR などに使えるが、和には使えない。
各値のコピーと演算の費用は各 $O(1)$ とする。

## 計算量

前計算・領域 $O(HW\log H\log W)$（各対数の最低値を $1$ とする）。照会 $O(1)$。
辺長が $0$ の空格子では、各入力行の幅検査のみを行う。
