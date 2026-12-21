---
title: 密実行列の指数関数
documentation_of: ../../daily/linear-algebra/DenseMatrixExponential.hpp
---

## 問題

有限の実成分を持つ正方行列 \\(A\\) に対して、
\\(\exp(A)=\sum_{k\ge0} A^k/k!\\) の近似値を求める。
行列は対称でなくてよい。一定係数の線形常微分方程式や連続時間遷移に使える。

## API

`dense_matrix_exponential(A, max_squarings=64)`:
long double の行列を渡す。正方でない場合や非有限成分は std::invalid_argument。
空行列の結果は空行列、零行列の結果は単位行列。

- value: 行列指数関数の近似。計算を完了できなければ空。
- required_squarings: スケールを元に戻すために必要な二乗回数。
- status: success、scaling_limit、arithmetic_failure。
  scaling_limit は二乗回数の予算超過、arithmetic_failure は分母行列の消去失敗や非有限な計算結果。

success は有限の結果が得られたことを表す。悪条件や強い非正規性に対して精度の保証はない。
浮動小数点の桁落ち・アンダーフローは起こりうる。

## 計算量

$N$ 次行列に対し Padé 近似と各二乗はそれぞれ $O(N^3)$ 時間、作業領域は $O(N^2)$。二乗回数 $S$ は入力のノルムによる。
\\(B=2^{-S}A\\) の行和ノルムを約 \\(1/2\\) 以下に抑え、対角 \\([8/8]\\) Padé 近似を求める。
偶数次部 \\(E\\) と奇数次部 \\(O\\) に分けて \\((E-O)X=E+O\\) をピボット付き消去で解き、
\\(X\\) を \\(S\\) 回二乗して元のスケールに戻す。逆行列は明示的に構築しない。

## 使用例

~~~cpp
#include "daily/linear-algebra/DenseMatrixExponential.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto r=dense_matrix_exponential({ {0,1},{0,0} });
    assert(r.status==MatrixExponentialStatus::success);
    assert(std::abs(r.value[0][1]-1)<1e-12L);
}
~~~
