---
title: べきモーメントから重みを復元
documentation_of: ../../daily/linear-algebra/PowerMomentInverse.hpp
---

## 問題

相異なる \(N\) 個の点 \(x_i\) と \(N\) 個のモーメント \(m_k\) が与えられる。
すべての \(0\le k<N\) で \(m_k=\sum_i w_i x_i^k\) を満たす
重み \(w_i\) を求める。転置 Vandermonde 系の求解にあたる。

## API

- `PowerMomentInverse<Field>(nodes)`: 厳密な体の相異なる点を指定する。
  重複を検出したときは `std::invalid_argument`。
- `solve(moments)`: 点の個数と同じ長さのモーメント列から、点の入力順に
  重みを返す。点 \(0\) に対しても \(0^0=1\) とする。長さ不一致は例外。
- `annihilator()`: 各点を根とするモニック多項式
  \(A(X)=\prod_i(X-x_i)\) の係数を低次から返す。
  \(N=0\) では空の重み列と \(A=1\) を扱う。
- 線形汎関数 \(L(X^k)=m_k\) を、各点の Lagrange 基底
  \(A(X)/((X-x_i)A'(x_i))\) に作用させると、その点の重みになる。
  すべての分子に対する値を、一つの補助多項式の評価として求める。

## 計算量

前処理・各求解とも \(O(N^2)\) 体演算、空間 \(O(N)\)。
\(N>0\) の前処理で除算を1回行い、各求解では除算を行わない。

## 使用例

~~~cpp
#include "daily/linear-algebra/PowerMomentInverse.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>

int main() {
    using F=eez::daily::ModInt<998244353>;
    const eez::daily::PowerMomentInverse<F> plan(std::vector<F>{0,3});
    auto w=plan.solve(std::vector<F>{11,21});
    assert((w==std::vector<F>{4,7}));
}
~~~
