---
title: 有限標数での多項式の平方因子分解
documentation_of: ../../daily/fps/SquarefreePolynomial.hpp
---

正の素標数 $p$ を持つ完全体上の多項式を、互いに素で重根を持たない因子とその重複度に分解する。

## API

- `squarefree_polynomial(f,p,zero,one,inv,frobenius_root)`：最高次係数と、モニックな因子・重複度の組を返す。係数は低次順。
- 同じ重複度の既約因子は1つの多項式にまとめる。既約因子まで分解するわけではない。
- `inv` は逆元、`frobenius_root(a)` は $b^p=a$ となる元を返す。素体では後者は恒等写像。
- $f=0$ は例外。非ゼロ定数なら因子は空。

## 計算量

導関数との最大公約数を繰り返し取り、導関数が零の残りには Frobenius 逆写像を適用する。次数を $N$ として、単純な長除算による上界は $O((N+1)^3)$ 体演算、$O(N+1)$ 領域。逆写像の呼び出しは $O(N)$ 回。

~~~cpp
#include "daily/fps/SquarefreePolynomial.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<2>;
    auto f=eez::daily::squarefree_polynomial(
        std::vector<F>{1,0,1},2,F{0},F{1},[](F x){return x.inv();},[](F x){return x;});
    assert(f.factors.size()==1 && f.factors[0].second==2 && f.factors[0].first.size()==2);
}
~~~
