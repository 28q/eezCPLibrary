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
  係数は `std::span<const std::complex<long double>>` で、低次数から順に渡す。末尾のゼロ係数を除いた次数が $256$ を超えると `std::length_error`。
  非ゼロ定数の結果は空、零多項式と非有限の係数は std::invalid_argument。
- ComplexRootsOptions: max_iterations は反復回数の上限。tolerance は \\(0<\mathrm{tolerance}<1\\)。
- ComplexPolynomialRoots: roots、iterations、max_scaled_relative_residual、status を返す。
  `status` は `converged`、`iteration_limit`、`breakdown`。反復なしで求まる単項式・一次式も `converged`。反復上限に達した場合は、その時点の近似を返す。
  スケール変換が表現範囲を越えた場合は根の列を空で返す場合がある。

係数と根は complex<long double>。根の順序は保証しない。
先頭のゼロ係数に対応する厳密なゼロ根は別に取り出す。スケール変換に失敗して空の根列を返す場合、残差が $0$ でも精度を意味しない。
converged は根の分離や重複度の証明ではない。重根・近接根・桁の異なる根では
収束しない場合や、残差が小さくても位置誤差が大きい場合がある。
報告する残差は、スケール変換済みの多項式 \\(q\\) について
\\(|q(z)|/\sum_j |q_j||z|^j\\) の最大値。誤差の保証区間ではない。

## 計算量

入力係数数を $L$、末尾のゼロ係数を除いた次数を $N$、反復数を $I$ とすると、時間 $O(L+IN^2)$、追加領域 $O(N)$。入力検査は、すべての係数を走査する。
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
