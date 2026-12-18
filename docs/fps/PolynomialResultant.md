---
title: 多項式の終結式
documentation_of: ../../daily/fps/PolynomialResultant.hpp
---

体上の2つの多項式 $A,B$ に対して、共通根の有無に対応する Sylvester 終結式 $\operatorname{Res}(A,B)$ を求める。

## API

- `polynomial_resultant(a,b,zero,one,inverse)`：係数を低次順に受け取る。$A$ がモニックなら、重複を含む $A$ の全根での $B$ の値の積と同じ。
- `inverse(x)` は非ゼロ元の逆元。少なくとも一方がゼロ多項式なら0、両方が非ゼロ定数なら1とする。
- 長除法を使う小～中規模向け。

## 計算量

次数を $N,M$ として、標準ユークリッド互除法で $O((N+M+1)^2)$ 体演算、$O(N+M+1)$ 領域。

~~~cpp
#include "daily/fps/PolynomialResultant.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F = eez::daily::ModInt<101>;
    auto r = eez::daily::polynomial_resultant(
        std::vector<F>{-2,1}, std::vector<F>{-5,1}, F{0},F{1},
        [](F x){return x.inv();});
    assert(r==F{-3});
}
~~~
