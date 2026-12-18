---
title: 円分多項式
documentation_of: ../../daily/fps/CyclotomicPolynomial.hpp
---

## 問題

正整数 \\(n\\) に対して、原始 \\(n\\) 乗根を根に持つモニック多項式
\\(\Phi_n(x)\\) の係数を求める。整数係数を指定の環に写した値も求められる。

## API

`cyclotomic_polynomial<Ring>(n, max_degree=1000000)`:
\\(n\\) は正の uint32_t。係数を低次数から長さ $\varphi(n)+1$ の `std::vector<Ring>` で返す。型 `Ring` は明示する。
\\(n=0\\) は std::invalid_argument。出力次数 \\(\varphi(n)\\) が予算を越えるか、係数配列の上限を越えれば `std::length_error`。$n=1$ は $x-1$ で、この場合も次数予算 $1$ が必要。

`Ring{}` が $0$、`Ring{1}` が $1$ を表し、加減算できる型を使う。係数の除算や逆元は不要で、合成数を法とする剰余環でも使える。
固定幅整数の途中値のオーバーフローは検査しない。円分多項式の計算を根の明示的な列挙や
剰余環上での既約因数分解として使う API ではない。

## 計算量

試し割りで相異なる素因数を求める。
素因数の個数を \\(\omega(n)\\)、次数を \\(D=\varphi(n)\\) とすると、
時間 \\(O(\sqrt n+2^{\omega(n)}D)\\)、空間 \\(O(D+2^{\omega(n)})\\)。

\\(n>1\\) では
\\(\Phi_n(x)=\prod_{d\mid n}(1-x^d)^{\mu(n/d)}\\) を使う。
指数が 1 の因子は降順の差分、指数が −1 の因子は昇順の累積で形式的に処理し、
次数が \\(D\\) を超える係数は作らない。指数が 0 の約数は列挙しない。

## 使用例

~~~cpp
#include "daily/fps/CyclotomicPolynomial.hpp"
#include <cassert>
int main() {
    const auto phi=eez::daily::cyclotomic_polynomial<int>(12);
    assert((phi==std::vector<int>{1,0,-1,0,1}));
}
~~~
