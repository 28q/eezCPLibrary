---
title: 線形漸化式の第 n 項（半環）
documentation_of: ../../daily/dp/LinearRecurrence.hpp
---

長さ $D$ の初期列と線形漸化式に対して、添字 $n$ の項を求める。
係数の引き算や逆元を必要としないので、min-plus などの可換半環でも使える。

## API

- `linear_recurrence_nth(initial,c,n,zero,one,add,mul)`：$f_n$ を返す。
  $k\ge D$ で $f_k=\sum_{j=0}^{D-1}c_j f_{k-D+j}$。係数は古い項から順に渡す。
- 初期項と係数の長さは同じ正の値。$n$ は 0 始まり、符号なし64ビット。
- 演算の省略時は `T{}`、`T{1}`、通常の加算・乗算。
  差し替える場合は可換半環の加法・乗法・各単位元を渡す。

## 計算量

$n\geq D$ で $O(D^2(1+\log n))$ 回の演算、作業領域 $O(D)$。
Kitamasa 法相当の係数積と降次数処理を二分累乗で行う。

~~~cpp
#include <cassert>
#include "daily/dp/LinearRecurrence.hpp"
int main() {
    assert(eez::daily::linear_recurrence_nth(std::vector{0LL,1LL}, std::vector{1LL,1LL}, 10) == 55);
}
~~~
