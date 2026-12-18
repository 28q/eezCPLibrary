---
title: 多項式列の一括積
documentation_of: ../../daily/fps/PolynomialProductMany.hpp
---

## 問題

複数の多項式と、必要なら係数数の上限 \(L\) が与えられる。すべての積、または \(x^L\) 未満の係数を求める。

## API

`polynomial_product_many(factors,multiply[,limit])`

係数環の乗法は可換とする。指定した `multiply(a,b)` に通常の多項式積を計算させる。
末尾の 0 は入力の長さに従って保持する。ただし空の因子が一つでもあれば空列、因子がなければ 1、上限 0 なら空列。
\(K\) は因子数、\(N=1+K+\text{入力係数総数}\)、\(a,b\) は各結合の入力長。\(M(s)\) は出力長 \(s\) の畳み込み時間。

## 計算量

時間 \(O(N+K\log(K+1)+\sum M(a+b-1))\)、保持する係数の総数は \(O(N)\)。畳み込みの作業領域は別。

## 使用例

~~~cpp
#include "daily/fps/PolynomialProductMany.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    const std::vector<std::vector<ntt::mint>> f{ {2},{1,1},{2,1} };
    assert(eez::daily::polynomial_product_many(f,ntt::convolution)==std::vector<ntt::mint>({4,6,2}));
}
~~~
