---
title: 有理関数の点補間
documentation_of: ../../daily/fps/RationalPointInterpolation.hpp
---

## 問題

相異なる \(N\) 個の点 \(x_i\)、値 \(y_i\)、次数上限 \(p,q\) が与えられる。
すべての点で \(Q(x_i)\ne 0\) かつ \(P(x_i)/Q(x_i)=y_i\) を満たす
\(\deg P\le p,\ \deg Q\le q\) の有理関数を求める。
\(p+q<N\) とし、存在する場合は同じ有理関数に一意に定まる。

## API

- `rational_point_interpolation<Field>(x,y,p,q)`:
  点と値は同じ長さの `span<const Field>`。係数型は厳密な体とする。
- 存在する場合、`numerator,denominator` に低次から係数を格納した
  既約の分子・分母を返す。分母の最高次係数は \(1\)、ゼロ多項式は空配列。
  存在しない場合は `std::nullopt`。
- サイズ不一致、点の重複、または \(p+q\ge N\) は `std::invalid_argument`。
- \(F(x_i)=y_i\) の補間多項式と \(M(X)=\prod_i(X-x_i)\) を作る。
  \((M,0),(F,1)\) に多項式 Euclid 法の行演算を適用し、
  \(P\equiv QF\pmod M\) を満たす基底を更新する。
  最初に分子次数が上限以下になった候補に対して、分母次数と点上の極を検査する。

## 計算量

時間 \(O(N^2)\) 体演算、空間 \(O(N)\)。

## 使用例

~~~cpp
#include "daily/fps/RationalPointInterpolation.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>

int main() {
    using F=eez::daily::ModInt<998244353>;
    std::vector<F> x{0,1,2};
    std::vector<F> y{F{1}/F{2},F{1}/F{3},F{1}/F{4}};
    auto r=eez::daily::rational_point_interpolation<F>(x,y,0,1);
    assert(r && r->numerator==std::vector<F>{1} && (r->denominator==std::vector<F>{2,1}));
}
~~~
