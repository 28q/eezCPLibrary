---
title: 逐次 Berlekamp–Massey・最短線形漸化式
documentation_of: ../../daily/dp/BerlekampMassey.hpp
---

体の要素列に値を1個ずつ追加し、現在の接頭辞と整合する最短の線形漸化式を求める。
有限の接頭辞に整合する式であり、未知の続きを予測できるとは限らない。同じ最小次数の式が複数あれば、そのうちの一つを返す。

## API

- `BerlekampMassey<T>()`：空列から始める。体の要素型を渡す。`T{}` が零元、`T(1)` が単位元で、厳密な加減乗算・零判定を要する。非零値の逆元は `inv()`（利用できなければ `T(1)/x`）で求める。
- `push(a)`：値を一つ追加して、最新の最小次数を返す。`size()` は観測数、`order()` は最小次数。
- `coefficients()`：次数 $D$ の係数を、最も古い項の係数から新しい項の係数の順に並べた長さ $D$ の `std::vector<T>` として返す。
  観測列の範囲で $i\ge D$ のとき $a_i=\sum_{j=0}^{D-1}c_j a_{i-D+j}$。
- 空列・全て零の列の次数は $0$。先頭が零の係数列でも、長さ $D$ を切り詰めてはいけない。次数0を `LinearRecurrence` に渡すことはできない。

## 計算量

追加後の次数を $D$ として、追加1回の処理時間は償却 $O(D)$（$D>0$、体演算を定数時間とした場合）。次数が0のままの追加は定数時間（償却）。次数が増えるときだけ逆元を1回計算する。
係数の取得は $O(D)$、観測数 $N$ で記憶領域は $O(N)$。

~~~cpp
#include <cassert>
#include "daily/dp/BerlekampMassey.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    using M = eez::daily::ntt998::mint;
    eez::daily::BerlekampMassey<M> bm;
    for (int x : {0,1,1,2,3,5,8}) bm.push(x);
    assert(bm.order() == 2 && (bm.coefficients() == std::vector<M>{1,1}));
}
~~~
