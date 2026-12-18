---
title: 逐次 Berlekamp–Massey・最短線形漸化式
documentation_of: ../../daily/dp/BerlekampMassey.hpp
---

体の要素列に値を1個ずつ追加し、現在の接頭辞と整合する最短の線形漸化式を求める。
未知の続きを予測できるとは限らない。

## API

- `BerlekampMassey<T>()`：空列から始める。型には正確な加減乗算・零判定と逆元（`inv()` または除算）が必要。
- `push(a)`：値を一つ追加して、最新の最小次数を返す。`size()` は観測数、`order()` は最小次数。
- `coefficients()`：次数 $D$ での係数列 $c$ を、古い項から順に返す。
  観測列の範囲で $i\ge D$ のとき $a_i=\sum_{j=0}^{D-1}c_j a_{i-D+j}$。
- 空列・全て零の列の次数は $0$。先頭が零の係数列でも、長さ $D$ を切り詰めてはいけない。

## 計算量

追加後の次数を $D$ として、追加1回は償却で $O(D+1)$ 回の体演算（逆元は高々1回）。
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
