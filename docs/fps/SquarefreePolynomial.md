---
title: 有限標数での多項式の平方因子分解
documentation_of: ../../daily/fps/SquarefreePolynomial.hpp
---

正の素標数を持つ完全体上の非零多項式に対して、重根を持たない因子と、その因子の重複度を求める。

## API

- `eez::daily::squarefree_polynomial(f,p,zero,one,inv,frobenius_root)`：低次順の係数列を受け取り、`leading` と `factors` を返す。$f=\mathrm{leading}\prod_i g_i^{m_i}$ で、各 `factors` 要素はモニックな因子 $g_i$ の係数列と重複度 $m_i$ の組。
- 異なる組の因子は互いに素。同じ重複度の既約因子は1つにまとめ、既約因子までは分解しない。組の重複度順は保証しない。
- `inv` は非零元の逆元。`frobenius_root(a)` は $b^p=a$ となる元を返し、$a=0$ にも対応すること。素体では後者は恒等写像。
- $p$ が実際の体の素標数であることは呼び出し側の条件。$p<2$ は `invalid_argument` だが、素数判定はしない。
- 最高次数側の零は無視。$f=0$ は `invalid_argument`。非零定数では `leading` がその定数で、因子列は空。

## 計算量

導関数との最大公約数を繰り返し取り、導関数が零の残りには Frobenius 逆写像を適用する。最高次数側の零を除いた係数列の長さを $N$ とする。単純な長除算による上界は $O(N^3)$ 体演算、$O(N)$ 領域（入力の正規化は別）。逆 Frobenius の呼び出しは $O(N)$ 回。非零定数では逆 Frobenius を呼ばない。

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
