---
title: 点代入付きの密な長方形集約
documentation_of: ../../daily/data-structure/DenseSegmentTree2D.hpp
---

縦 $H$・横 $W$ の格子への点代入と長方形照会に対し、指定長方形の最小値などを求める。

## API

- `DenseSegmentTree2D(grid,identity,op)` または `DenseSegmentTree2D(H,W,identity,op)`：入力格子、または全点単位元から構築。
- `set(y,x,v)` / `get(y,x)`：点の代入と取得。添字は $0$ 始まり。
- `fold(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ を集約。空領域の値は単位元。

演算は結合的・可換で、単位元があること。最小・最大・GCDなど、逆元のない演算にも使える。
点加算と和だけならメモリ定数の小さい2次元 Fenwick 木も選べる。

## 計算量

構築と領域は $O(HW)$。格子が空の場合、入力行の幅検査は $O(H)$。
更新・照会は $O(\log H\log W)$（各対数は最低 $1$）、点取得は $O(1)$。
