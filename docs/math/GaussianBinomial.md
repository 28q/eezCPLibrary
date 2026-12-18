---
title: ガウス二項係数
documentation_of: ../../daily/math/GaussianBinomial.hpp
---

$n,k,q$ に対してガウス二項係数 $\binom nk_q$ を求める。素数位数の体では $n$ 次元空間の $k$ 次元部分空間の個数にもなる。

## API

- `gaussian_binomial_row(n,k,q,zero,one)`：同じ $n$ に対し、添字 $0$ から $\min(n,k)$ までを返す。任意の環で扱え、除算はしない。
- `GaussianBinomialPrime(p,q,N)`：$p$ は32ビット素数。`choose(n,k)` は固定した $q$ で $n\le N$ の値を法 $p$ で返す。$k>n$ は0。
- $q=0,1$ と、$q$ が法 $p$ における1の冪根の場合も扱う。

## 計算量

1行の取得は $K=\min(n,k)$ として $O(n(1+K))$ 時間、$O(1+K)$ 領域。素数版は $O(N+\sqrt p)$ 前計算、$O(N+1)$ 領域、$O(1+\log_p(N+1))$ 照会。位数で分けたあと通常の Lucas 則を使う。

~~~cpp
#include "daily/math/GaussianBinomial.hpp"
#include <cassert>
int main() {
    eez::daily::GaussianBinomialPrime c(5,2,100);
    assert(c.choose(2,1)==3 && c.choose(4,1)==0 && c.choose(6,2)==1);
}
~~~
