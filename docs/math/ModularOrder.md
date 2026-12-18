---
title: 乗法位数・原始根
documentation_of: ../../daily/math/ModularOrder.hpp
---

正の法 $M$ と整数 $a$ に対して、$a^k\equiv1\pmod M$ を満たす最小の正整数 $k$ を求める。また、単元群が巡回なら最小の非負生成元を求める。

## API

- `eez::daily::ModularOrder(M)`：$1\le M\le 2^{32}-1$ の標準版。試し割りで前計算する。大きな法では素因数指定版を使う。
- `eez::daily::ModularOrder(M,factors,phi_factors)`：符号なし64ビットの法。$M$ と $\varphi(M)$ の素因数をそれぞれすべて渡す。
  各素因数は1回ずつでよく、重複してもよい。法0・不完全な因数列・対象を割り切れない値などには `invalid_argument`。各因数の素数性は検査しない。
- `modulus()`・`totient()`：法と $\varphi(M)$。
- `order(a)`：`uint64_t` の $a$ を法 $M$ に還元し、単元なら乗法位数、単元でなければ `nullopt`。
- `primitive_root()`：最小の非負生成元。単元群が巡回でなければ `std::nullopt`。
  法 $1$ では自明群として生成元は $0$、その位数は $1$ とする。

## 計算量

標準版の試し割りは最悪 $O(\sqrt M)$。
位数の照会は、重複込みの素因数個数を $K=\Omega(\varphi(M))$ として、
$O((K+1)\log M)$ 回の剰余乗算（$M\ge 2$）。積が64ビットを超える場合の各乗算は $O(\log M)$。
生成元は小さい候補から調べる。巡回群でも候補の探索には最悪 $O(M)$ 回の位数照会がかかる上界で、単なる剰余累乗1回分の処理ではない。法1では照会は定数時間。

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
