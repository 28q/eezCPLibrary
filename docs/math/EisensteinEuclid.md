---
title: Eisenstein 整数の Euclid 互除法
documentation_of: ../../daily/math/EisensteinEuclid.hpp
---

## 問題

二つの Eisenstein 整数 \(a+b\omega\) が与えられる。余り付き除算、最大公約数、Bézout 係数を求める。

## API

`EisensteinInteger<Z>, eisenstein_divmod, eisenstein_gcd, eisenstein_extended_gcd`

\(\omega^2+\omega+1=0\)。座標を `a,b` とし、ノルムは \(a^2-ab+b^2\)。
`eisenstein_divmod(x,y)` は \(x=qy+r\) と \(N(r)<N(y)\) を満たす商と余り。0 除算は例外。
拡張版は \(g=xu+yv\) を満たす `gcd,u,v`。最大公約数は 6 個の単元倍のうち座標対が辞書順最大のものに統一する。
\(Q\) は入力ノルムの最大値。型 Z は負数と正確な整数算術をサポートし、ノルム、積、Bézout 係数などすべての中間値を収める必要がある。固定幅型でのあふれは検査しない。

## 計算量

余り付き除算は定数回、互除法 \(O(\log(Q+2))\) 回の整数算術。追加領域は定数個の整数。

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
