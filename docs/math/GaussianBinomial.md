---
title: ガウス二項係数
documentation_of: ../../daily/math/GaussianBinomial.hpp
---

$n,k,q$ に対してガウス二項係数 $\binom{n}{k}_q$ を求める。素数冪 $q$ に対して、これは位数 $q$ の有限体上の $n$ 次元空間に含まれる $k$ 次元部分空間の個数に等しい。

## API

- `eez::daily::gaussian_binomial_row(n,k,q,zero,one)`：同じ $n$ に対し、添字 $0$ から $\min(n,k)$ までを返す。任意の環で扱え、除算はしない。
- `eez::daily::GaussianBinomialPrime(p,q,N)`：$p$ は `uint32_t` の素数で、合成数や $p<2$ は `invalid_argument`。$q$ は法 $p$ に還元する。
- `choose(n,k)`：固定した $q$ で $n\le N$ の値を法 $p$ で返す。$n>N$ は `out_of_range`、範囲内で $k>n$ なら0。
- 法 $p$ で $q=0$ のとき、$k\le n$ なら1。$q=1$ のときは通常の二項係数になる。一般の非零 $q$ では乗法位数を使い、必要に応じて Lucas 則で計算する。

## 計算量

1行の取得は $K=\min(n,k)$ として $O(n(1+K))$ 時間、$O(1+K)$ 領域。素数版は $O(N+\sqrt p)$ 前計算、$O(N)$ 領域（$N=0$ は定数）、$O(1+\log_p(N+1))$ 照会。位数で分けたあと通常の Lucas 則を使う。

~~~cpp
#include "daily/math/GaussianBinomial.hpp"
#include <cassert>
int main() {
    eez::daily::GaussianBinomialPrime c(5,2,100);
    assert(c.choose(2,1)==3 && c.choose(4,1)==0 && c.choose(6,2)==1);
}
~~~
