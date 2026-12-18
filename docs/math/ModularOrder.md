---
title: 乗法位数・原始根
documentation_of: ../../daily/math/ModularOrder.hpp
---

法 $M$ と剰余 $a$ に対して、$a^k\equiv 1\pmod M$ を満たす最小の正の $k$ を求める。
単元群が巡回なら、その生成元も求められる。

## API

- `ModularOrder(M)`：$1\le M\le 2^{32}-1$ の標準版。試し割りで前計算する。
- `ModularOrder(M,factors,phi_factors)`：符号なし64ビットの法。$M$ と $\varphi(M)$ の素因数をそれぞれすべて渡す。
  重複は可。合成数を因数として混ぜないこと。各因数の素数性は検査しない。
- `modulus()`・`totient()`：法と $\varphi(M)$。
- `order(a)`：乗法位数。$a$ が単元でなければ `std::nullopt`。
- `primitive_root()`：最小の非負生成元。単元群が巡回でなければ `std::nullopt`。
  法 $1$ では自明群として生成元は $0$、その位数は $1$ とする。

## 計算量

標準版の試し割りは最悪 $O(\sqrt M)$。
位数の照会は、重複込みの素因数個数を $K=\Omega(\varphi(M))$ として、
$O((K+1)\log M)$ 回の剰余乗算（$M\ge 2$）。積が64ビットを超える場合の各乗算は $O(\log M)$。
生成元は小さい候補から調べる。候補の探索は最悪 $O(M)$ 回の位数照会。

~~~cpp
#include <cassert>
#include "daily/math/ModularOrder.hpp"
int main() {
    const eez::daily::ModularOrder m(14);
    assert(m.totient() == 6);
    assert(m.order(9) == 3 && !m.order(2));
    assert(m.primitive_root() == 3);
}
~~~
