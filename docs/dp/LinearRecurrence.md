---
title: 線形漸化式の第 n 項（半環）
documentation_of: ../../daily/dp/LinearRecurrence.hpp
---

長さ $D$ の初期列と線形漸化式に対して、添字 $n$ の項を求める。
係数の引き算や逆元を必要としないので、min-plus などの可換半環でも使える。

## API

- `linear_recurrence_nth(initial,c,n,zero,one,add,mul)`：$f_n$ を返す。
  $k\ge D$ で $f_k=\sum_{j=0}^{D-1}c_j f_{k-D+j}$。係数は古い項から順に渡す。
- 初期項と係数は同じ正の長さの `std::vector<T>`。空列または長さの不一致は `std::invalid_argument`。添字 $n$ は0始まりで `std::uint64_t`、$0\le n<D$ なら初期項を直接返す。
- 演算の省略時は `T{}`、`T{1}`、通常の加算・乗算。
  差し替える場合は可換半環の加法・乗法・各単位元を渡す。min-plus では `zero` に到達不能を表す値、`one` に数値の0を渡し、`mul` が到達不能や加算のオーバーフローを処理すること。

## 計算量

$n\ge D$ かつ $n\ge2$ で $O(D^2\log n)$ 回の半環演算、作業領域 $O(D)$。$n<D$ は定数時間、$n=D=1$ は定数回の演算。
Kitamasa 法相当の係数積と降次数処理を二分累乗で行う。

~~~cpp
#include <cassert>
#include "daily/dp/LinearRecurrence.hpp"
int main() {
    assert(eez::daily::linear_recurrence_nth(std::vector{0LL,1LL}, std::vector{1LL,1LL}, 10) == 55);
}
~~~
