---
title: 2次元 Fenwick 木（密な格子）
documentation_of: ../../daily/data-structure/FenwickTree2D.hpp
---

縦 $H$・横 $W$ の値が与えられる。点の値を更新し、半開長方形に含まれる値の総和を求める。

## API

- `FenwickTree2D<T>(H,W)`：全て $0$ の格子を構築。行列を渡す構築も可能。
- `add(y,x,delta)` / `set(y,x,v)`：点加算・代入。`get(y,x)`：点取得。
- `prefix_sum(y,x)`：$[0,y)\times[0,x)$、`sum(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ の和。

行・列とも $0$ 始まり。$T{}$ は加法単位元で、加減算の中間値も表現可能とする。
長方形が空なら和は単位元。不正な添字・不揃いの入力行は例外。
疎な点だけを扱う場合は登録式の `RegisteredFenwick2D` を参照。

## 計算量

構築と領域は $O(HW)$（入力が幅 $0$ の行列では行の検査に $O(H)$）。
更新・取得・照会は $O(\log(H+1)\log(W+1))$。
