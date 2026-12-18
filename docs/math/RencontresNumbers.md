---
title: 完全順列と不動点の個数
documentation_of: //daily/math/RencontresNumbers.hpp
---

## 問題

整数 \(n\) が与えられる。固定点を持たない順列の個数、または固定点がちょうど \(k\) 個の順列の個数を求める。

## API

`derangement_numbers<T>(n), rencontres_numbers<T>(n)`

`derangement_numbers<T>(n)` は大きさ 0 から n の完全順列表。
`rencontres_numbers<T>(n)` は大きさ n を固定し、固定点数 0 から n の個数表。
完全順列は \(D_0=1, D_1=0, D_i=(i-1)(D_{i-1}+D_{i-2})\)。
固定点数別の表は \(\binom{n}{k}D_{n-k}\)。除算が不要なので合成数法でも使える。
型 T の加算・乗算・サイズからの変換が必要。固定幅整数でのオーバーフローは呼出側で避ける。

## 計算量

完全順列表は時間 \(O(n+1)\)、固定点個数別の表は \(O((n+1)^2)\)。メモリはいずれも \(O(n+1)\)。

## 使用例

~~~cpp
#include "daily/math/RencontresNumbers.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto d = eez::daily::derangement_numbers<long long>(4);
    const auto f = eez::daily::rencontres_numbers<long long>(4);
    assert(d[4] == 9 && f[2] == 6 && f[4] == 1);
}
~~~
