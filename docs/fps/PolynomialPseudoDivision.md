---
title: 多項式の擬除算
documentation_of: ../../daily/fps/PolynomialPseudoDivision.hpp
---

可換環上の多項式 $A,B$ に対して、$B$ の最高次係数が可逆でなくても除算に相当する商と余りを求める。

## API

- `polynomial_pseudo_divide(a,b,zero,one)`：`scale,quotient,remainder` を返す。係数は低次順。
- $sA=BQ+R$、$\deg R<\deg B$。ここで $s=\mathrm{lc}(B)^{\max(0,\deg A-\deg B+1)}$。
- ゼロ多項式を空列として返す。ゼロの除数は例外。零因子がある環では $s=0$ になることもある。

## 計算量

長さを $N,M$、更新回数を $K=\max(0,N-M+1)$ として $O(N+M+KN)$ 環演算、$O(N+M)$ 領域。逆元は不要。

~~~cpp
#include "daily/fps/PolynomialPseudoDivision.hpp"
#include <cassert>
int main() {
    auto v = eez::daily::polynomial_pseudo_divide(
        std::vector<long long>{0,0,1},std::vector<long long>{1,2},0LL,1LL);
    assert(v.scale==4 && v.quotient[0]==-1 && v.quotient[1]==2 && v.remainder[0]==1);
}
~~~
