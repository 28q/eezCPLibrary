---
title: 2次元 Fenwick 木（密な格子）
documentation_of: ../../daily/data-structure/FenwickTree2D.hpp
---

縦 $H$、横 $W$ の格子に対して、点の値を更新し、指定された半開長方形の総和を求める。

## API

- `FenwickTree2D<T>(H,W)`：全要素が $0$ の格子を構築。
  `FenwickTree2D(grid)`：既存の行列から構築。行がなければ $0\times0$ と扱います。
  `height()`、`width()` は行数・列数。
- `add(y,x,delta)` / `set(y,x,v)`：点加算・代入。`get(y,x)`：点取得。
- `prefix_sum(y,x)`：$[0,y)\times[0,x)$、`sum(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ の和。

行・列とも $0$ 始まり。$T{}$ は加法単位元で、加算は可換・結合的であること。差を取れる可換群の演算を使い、加減算の中間値も表現可能とする。順序に依存する積には使えない。
長方形が空なら和は単位元。添字は引数順に「行、列」。範囲外の添字や逆順区間は std::out_of_range、幅の異なる入力行は std::invalid_argument。
疎な点だけを扱う場合は登録式の `RegisteredFenwick2D` を参照。

## 計算量

構築・領域は $O(HW)$。ただし幅 $0$ の行列を渡した場合は、各行の検査に $O(H)$ 時間を使います。
更新・取得・照会は $O(\log H\log W)$。長さ1の軸ではその因子を1とする。空の格子では、有効な和の照会は定数時間。
