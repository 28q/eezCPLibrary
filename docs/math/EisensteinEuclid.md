---
title: Eisenstein 整数の Euclid 互除法
documentation_of: ../../daily/math/EisensteinEuclid.hpp
---

## 問題

二つの Eisenstein 整数 \(a+b\omega\) が与えられる。余り付き除算、最大公約数、Bézout 係数を求める。

## API

`EisensteinInteger<Z>, eisenstein_divmod, eisenstein_gcd, eisenstein_extended_gcd`

\(\omega^2+\omega+1=0\)。`EisensteinInteger<Z>{a,b}` は \(a+b\omega\) を表す。`norm()` は \(a^2-ab+b^2\)、`conjugate()` の座標は \((a-b,-b)\)。
`eisenstein_divmod(x,y)` は \(x=qy+r\) を満たす \((q,r)\) を返す。\(x/y\) の2座標の床・天井の組を調べ、ノルムが最小の余りを選ぶ。同点でも一組だけ返す。\(y=0\) は `std::domain_error`。
拡張版は \(g=xu+yv\) を満たす `gcd,u,v`。最大公約数は6個の単元倍のうち座標対が辞書順最大のものに統一する。両入力が0なら最大公約数も0。`eisenstein_gcd` は内部で拡張版を呼び出すため、係数が不要でも中間値の条件は同じ。
\(Q\) は入力ノルムの最大値。型 Z は負数と正確な整数算術をサポートし、ノルム、積、Bézout 係数などすべての中間値を収める必要がある。固定幅型でのあふれは検査しない。

## 計算量

両座標を最も近い整数に丸めた候補だけでも \(N(r)\le3N(y)/4\) となるため、最良候補のノルムも同じ上界を満たす。余り付き除算は定数回、互除法は \(Q\ge2\) で \(O(\log Q)\) 回の整数算術。追加領域は定数個の整数（多倍長型のビット計算量は別）。

## 使用例

~~~cpp
#include "daily/math/EisensteinEuclid.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    using E=eez::daily::EisensteinInteger<long long>;
    const E a{4,2},b{2,1};
    const auto g=eez::daily::eisenstein_extended_gcd(a,b);
    assert(g.gcd==a*g.u+b*g.v && g.gcd.norm()==3);
}
~~~
