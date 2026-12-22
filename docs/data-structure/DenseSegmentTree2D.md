---
title: 点代入付きの密な長方形集約
documentation_of: ../../daily/data-structure/DenseSegmentTree2D.hpp
---

縦 $H$・横 $W$ の格子への点代入と長方形照会に対し、指定長方形の最小値などを求める。

## API

- `DenseSegmentTree2D(grid,identity,op)` または `DenseSegmentTree2D(H,W,identity,op)`：入力格子、または全点が単位元の格子から構築。`height()` と `width()` は行数・列数。
- `set(y,x,v)` / `get(y,x)`：点の代入と取得。添字は $0$ 始まり。
- `fold(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ を集約。空領域の値は単位元。

行長が異なれば `std::invalid_argument`。空の入力行列は $0\times0$ ですが、寸法を直接指定すれば $0\times W$ も作れます。
逆順・範囲外の端点は、空領域でも `std::out_of_range`。
演算は結合的・可換で、両側単位元があり、`const` で呼び出せること。最小・最大・GCDなど、逆元のない演算にも使える。
点加算と和だけならメモリ定数の小さい2次元 Fenwick 木も選べる。

## 計算量

縦横が正なら、構築と領域は $O(HW)$。一方が $0$ の格子では集約表を確保しません。
幅 $0$ の行列を渡す場合は、行長の検査に $O(H)$ 時間を使います。
更新・照会は $O(\log H\log W)$、点取得は $O(1)$。長さ1の軸ではその因子を1とし、空領域の照会は定数時間。
