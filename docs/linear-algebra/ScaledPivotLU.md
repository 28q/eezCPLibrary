---
title: 行スケール付き部分ピボット LU 分解
documentation_of: ../../daily/linear-algebra/ScaledPivotLU.hpp
---

## 問題

実正方行列 \\(A\\) と複数の右辺に対して、\\(Ax=b\\) や \\(A^\mathsf{T}x=b\\) を近似的に解く。
前計算を使い回し、行列式の符号と絶対値の対数も求める。

## API

- `ScaledPivotLU(A,pivot_tolerance)`: 有限成分の正方行列を long double で受け取る。
  既定の許容誤差は long double のイプシロンの 64 倍。
- `status()` / `usable()`: ready、small_pivot、nonfinite_factor。
  行を正規化した後の消去において、主成分が許容誤差以下なら small_pivot。
  これは真の行列式がゼロであることの証明ではない。
- `solve(b)` / `solve_transposed(b)`: 通常・転置の方程式を解く。
  利用できない分解では std::nullopt。求解の結果が非有限なら std::overflow_error。
- `determinant_log()`: 行列式の符号と \\(\log|\det A|\\)。
  利用できない分解では std::nullopt。空行列の行列式は 1。

形状・右辺長・有限性・許容誤差 \\(0\le t<1\\) に違反すると std::invalid_argument。
各行をその最大絶対成分で正規化してから最大絶対値のピボットを選ぶ。
行スケールの極端な差には対応しやすいが、悪条件を解消したり結果の誤差を保証したりするものではない。

## 計算量

次数 \\(N\\) として前計算 \\(O(N^3)\\)、求解一回 \\(O(N^2)\\)、対数行列式 \\(O(N)\\)、
保存領域 \\(O(N^2)\\)。
\\(P D^{-1} A=LU\\) を保存し、\\(D\\) を元の行スケール、\\(P\\) を行交換の置換として
右辺を変換した後、三角系を二つ解く。転置方程式でも同じ因子を使う。

## 使用例

~~~cpp
#include "daily/linear-algebra/ScaledPivotLU.hpp"
#include <cassert>
#include <cmath>
int main() {
    const eez::daily::ScaledPivotLU lu({ {2,1},{0,3} });
    const std::vector<long double> b{4,3};
    const auto solution=lu.solve(b);
    assert(solution&&std::abs((*solution)[0]-1.5L)<1e-12L&&std::abs((*solution)[1]-1)<1e-12L);
    assert(lu.determinant_log()->sign==1);
}
~~~
