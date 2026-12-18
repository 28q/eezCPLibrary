---
title: 素数法の組合せ・順列
documentation_of: ../../daily/math/PrimeCombinatorics.hpp
---

素数 $p$ と上限 $N<p$ が与えられる。
同じ法 $p$ に対し、二項係数・順列数・重複組合せ数を求める。

## API

- `PrimeCombinatorics(p, N)`：階乗と逆階乗を前計算する。引数は符号なし32ビット整数。
  素数判定を含め $O(N+\sqrt p)$ 時間・$O(N)$ 空間。
  $p$ が素数でないか $N\geq p$ なら `std::invalid_argument`。
- `modulus()`, `limit()`：法 $p$ と前計算上限 $N$ を返す。
- `factorial(n)`, `inv_factorial(n)`：$0\leq n\leq N$ で $n!$ と $(n!)^{-1}$。
- `inverse(n)`：$1\leq n\leq N$ で $n^{-1}$。
- `choose(n,k)`, `permute(n,k)`：$0\leq n\leq N$ で $\binom{n}{k}$ と $n(n-1)\cdots(n-k+1)$。
  $k>n$ なら $0$。
- `multi_choose(n,k)`：$n$ 種類から重複を許して $k$ 個選ぶ個数 $\binom{n+k-1}{k}$。
  $k=0$ なら $1$、$n=0<k$ なら $0$。それ以外は $n+k-1\leq N$ が必要。

すべての照会は $O(1)$。数値は $[0,p)$ の剰余で返す。
合成数法や $n\geq p$ の二項係数には `CompositeBinomial` を参照。

~~~cpp
#include <cassert>
#include "daily/math/PrimeCombinatorics.hpp"

int main() {
    const eez::daily::PrimeCombinatorics c(998244353, 100);
    assert(c.choose(10, 3) == 120);
    assert(c.permute(10, 3) == 720);
    assert(c.multi_choose(3, 4) == 15);
}
~~~
