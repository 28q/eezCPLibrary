---
title: 多項式の擬除算
documentation_of: ../../daily/fps/PolynomialPseudoDivision.hpp
---

可換環上の多項式 $A,B$ に対して、除数の最高次係数で割らずに、多項式の擬商・余り・被除数に掛けた係数を求める。

## API

- `eez::daily::polynomial_pseudo_divide(a,b,zero,one)`：係数を低次順の `std::vector` で渡し、`scale`・`quotient`・`remainder` を返す。最高次数側の零は無視する。
- $sA=BQ+R$ を満たし、余り $R$ は零または $\deg R<\deg B$。$A$ が零または $\deg A<\deg B$ なら $(s,Q,R)=(1,0,A)$。それ以外なら $s=\operatorname{lc}(B)^{\deg A-\deg B+1}$。
- 戻り値の零多項式は空列。零の除数には `invalid_argument`。零因子がある環では $s=0$ になることもあり、通常の商への変換は保証しない。

## 計算量

入力の係数列長を $N_0,M_0$、最高次数側の零を除いた長さを $N,M$ とする。
更新回数 $K=\max(0,N-M+1)$ として時間 $O(N_0+M_0+KN)$、領域 $O(N_0+M_0)$。逆元や除算は不要。途中値の収まる係数型を使う。

~~~cpp
#include "daily/fps/PolynomialPseudoDivision.hpp"
#include <cassert>
int main() {
    auto v = eez::daily::polynomial_pseudo_divide(
        std::vector<long long>{0,0,1},std::vector<long long>{1,2},0LL,1LL);
    assert(v.scale==4 && v.quotient[0]==-1 && v.quotient[1]==2 && v.remainder[0]==1);
}
~~~
