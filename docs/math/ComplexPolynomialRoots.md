---
title: 複素係数多項式の全根の数値近似
documentation_of: ../../daily/math/ComplexPolynomialRoots.hpp
---

## 問題

有限の複素数係数を持つ 1 変数多項式に対して、
実根に限らずすべての複素根の数値近似を求める。
近似の終了理由と残差の目安も返す。

## API

- `complex_polynomial_roots(coefficients, options)`:
  係数は低次数から順に渡す。末尾のゼロ係数を無視し、次数は高々 256。
  非ゼロ定数の結果は空、零多項式と非有限の係数は std::invalid_argument。
- ComplexRootsOptions: max_iterations は反復回数の上限。tolerance は \\(0<\mathrm{tolerance}<1\\)。
- ComplexPolynomialRoots: roots、iterations、max_scaled_relative_residual、status を返す。
  status は converged（補正量と残差が許容内）、iteration_limit、breakdown のいずれか。
  スケール変換が表現範囲を越えた場合は根の列を空で返す場合がある。

係数と根は complex<long double>。根の順序は保証しない。
先頭のゼロ係数に対応する厳密なゼロ根は別に取り出す。
converged は根の分離や重複度の証明ではない。重根・近接根・桁の異なる根では
収束しない場合や、残差が小さくても位置誤差が大きい場合がある。
報告する残差は、スケール変換済みの多項式 \\(q\\) について
\\(|q(z)|/\sum_j |q_j||z|^j\\) の最大値。誤差の保証区間ではない。

## 計算量

次数 \\(N\\)、反復数 \\(I\\) に対して時間 \\(O(N+IN^2)\\)、空間 \\(O(N)\\)。
係数の大きさで変数を 2 の冪によりスケールし、各近似点に対して
Aberth–Ehrlich 法の他の点からの反発を含む Newton 補正を同時に行う。

## 使用例

~~~cpp
#include "daily/math/ComplexPolynomialRoots.hpp"
#include <cassert>
#include <complex>
int main() {
    using C=std::complex<long double>;
    const std::vector<C> p{1,0,1};
    const auto result=eez::daily::complex_polynomial_roots(p);
    assert(result.status==eez::daily::ComplexRootsStatus::converged);
    assert(result.roots.size()==2);
    for (const auto z:result.roots) assert(std::abs(z*z+C{1})<1e-8L);
}
~~~
