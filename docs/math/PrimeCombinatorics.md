---
title: 素数法の組合せ・順列
documentation_of: ../../daily/math/PrimeCombinatorics.hpp
---

素数 $p$ と前計算上限 $N<p$ に対して、二項係数・順列数・重複組合せ数を法 $p$ で求める。

## API

- `eez::daily::PrimeCombinatorics(p, N)`：階乗と逆階乗を前計算する。引数は符号なし32ビット整数。
  素数判定を含め $O(N+\sqrt p)$ 時間。階乗と逆階乗の表をそれぞれ $N+1$ 要素保持する。
  $p$ が素数でないか $N\geq p$ なら `std::invalid_argument`。
- `modulus()`, `limit()`：法 $p$ と前計算上限 $N$ を返す。
- `factorial(n)`, `inv_factorial(n)`：$0\leq n\leq N$ で $n!$ と $(n!)^{-1}$。
- `inverse(n)`：$1\leq n\leq N$ で $n^{-1}$。
- `choose(n,k)`, `permute(n,k)`：$0\leq n\leq N$ で $\binom{n}{k}$ と $n(n-1)\cdots(n-k+1)$。
  $k>n$ なら $0$。
- `multi_choose(n,k)`：$n$ 種類から重複を許して $k$ 個選ぶ個数 $\binom{n+k-1}{k}$。
  $k=0$ なら $1$、$n=0<k$ なら $0$。それ以外は $n+k-1\leq N$ が必要。

引数と戻り値は `uint32_t`。照会の範囲条件は呼び出し側で保証する。範囲外の場合に例外や0を返すことは保証しない。
すべての照会は $O(1)$。数値は $[0,p)$ の剰余で返す。
合成数法や $n\ge p$ の二項係数には `CompositeBinomial` を参照。ただし、同実装には表の予算と表を使わない場合の項数制限がある。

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
