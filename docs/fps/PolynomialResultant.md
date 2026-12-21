---
title: 多項式の終結式
documentation_of: ../../daily/fps/PolynomialResultant.hpp
---

体上の2つの多項式 $A,B$ に対して、代数閉包での共通根の判定に使える Sylvester 終結式を求める。

## API

- `eez::daily::polynomial_resultant(a,b,zero,one,inverse)`：係数を低次順の `std::vector` で受け取り、終結式を係数型で返す。最高次数側の零は無視する。
- 両方が非零なら $\operatorname{Res}(A,B)=\operatorname{lc}(A)^{\deg B}\prod_{A(\alpha)=0}B(\alpha)$。根は代数閉包で重複度込み。非零多項式どうしでは、値が0であることと共通根があることは同値。
- `inverse(x)` は非零元の逆元。片方でも零多項式なら0、両方が非零定数なら1。$B$ が非零定数 $b$ で $A$ が非零なら $b^{\deg A}$。
- 長除法を使う小～中規模向け。

## 計算量

最高次数側の零も含む係数列長を $N,M$ とすると、標準ユークリッド互除法で $O((N+M)^2)$ 体演算、$O(N+M)$ 領域。両方の係数列が空なら定数。逆元は余り計算ごとに1回。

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
