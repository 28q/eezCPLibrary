---
title: 対称実行列の Jacobi 固有値分解
documentation_of: ../../daily/linear-algebra/SymmetricJacobiEigen.hpp
---

## 問題

密な対称実行列に対して、符号を保った固有値の列と、
対応する正規直交固有ベクトルを近似する。
特異値分解と異なり、負の固有値を絶対値に置き換えない。

## API

- `symmetric_jacobi_eigen(A,tolerance=1e-14L,max_sweeps=80)`:
  有限の long double を持つ正方・対称行列を渡す。対称性は値が厳密に一致することを要求する。非対称・非正方・非有限な入力は `std::invalid_argument`。
- eigenvalues は昇順、eigenvectors[j][i] は第 j 固有ベクトルの第 i 成分。
  同じ固有値や近い固有値の固有ベクトルの向き・基底は指定しない。空行列なら空の固有値・固有ベクトル列が `converged` で返る。
- status は converged、sweep_limit、overflow。
  converged は正規化して回転した行列の非対角成分の最大絶対値
  max_scaled_off_diagonal が許容誤差以下。sweeps は全組の走査回数。
  `sweep_limit` では打ち切り時の近似を返す。上限0も指定でき、初期状態で許容誤差内なら `converged`、そうでなければ未回転の近似を返す。非有限の固有値があれば `overflow` になり、固有値・固有ベクトルはともに空。

許容誤差は \\(0<\mathrm{tolerance}<1\\)。
初期行列は最大絶対成分で正規化する（零行列はそのまま）。
停止条件は変換後の非対角成分を測るもので、固有値の誤差区間を証明する機能ではない。

## 計算量

次数 \\(N\\)、走査回数 \\(I\\) に対して時間 \\(O(N^2+IN^3)\\)、補助空間 \\(O(N^2)\\)。
各走査で成分を一組ずつ選び、直交相似変換を掛けて非対角成分を消す。
固有ベクトルは使った回転を単位行列に適用して求める。

## 使用例

~~~cpp
#include "daily/linear-algebra/SymmetricJacobiEigen.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto r=symmetric_jacobi_eigen({ {1,2},{2,1} });
    assert(r.status==SymmetricEigenStatus::converged);
    assert(std::abs(r.eigenvalues[0]+1)<1e-12L&&std::abs(r.eigenvalues[1]-3)<1e-12L);
}
~~~
