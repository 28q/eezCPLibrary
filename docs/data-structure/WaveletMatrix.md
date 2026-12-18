---
title: 静的 Wavelet Matrix（区間順位・度数）
documentation_of: ../../daily/data-structure/WaveletMatrix.hpp
---

更新のない数列 $a$ と区間 $[l,r)$ に対し、区間内で $k$ 番目の値や、指定した値域に入る要素数を求める。
値は整数に限らず、`<` による狭義弱順序で比較できる型を使えます。

## API

- `WaveletMatrix(a)`：`vector<T>` から構築。`size()` は長さ。
- `kth(l,r,k)`：昇順で $0$ 始まりの $k$ 番目を返す。$0\le k<r-l$ が必要。
- `count_less(l,r,x)`：$x$ 未満の要素数。
- `count(l,r,x)`：$x$ と順序上同値な要素数。`count(l,r,lo,hi)`：値域 $[lo,hi)$ に入る要素数。
- `predecessor(l,r,x)`：$x$ 未満の最大値。`successor(l,r,x)`：$x$ 以上の最小値。なければ `nullopt`。

区間は $0\le l\le r\le |a|$。値域は $hi<lo$ でないことが必要で、同値なら答えは $0$ です。
度数と前後の値は、空区間にも照会できます。
不正な区間、逆順の値域、範囲外の順位は前提違反。assert で検査し、例外や nullopt で返す API ではない。
順位は重複を含みます。比較同値だが別の表現を持つ要素は、同値類の代表が返ります。

## 計算量

$N$ を要素数、$\sigma$ を比較で区別できる値の数とする。
構築 $O(N\log N)$、領域 $O(N\log\sigma)$、各照会 $O(\log\sigma)$。
$N\le1$ の構築は定数時間。$\sigma\le1$ の場合は領域 $O(N)$、各照会は定数時間。
簡潔さを優先して、各段の累積個数を整数配列で保持します。
