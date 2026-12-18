---
title: 線形計画の二段階シンプレックス法
documentation_of: ../../daily/optimization/SimplexLinearProgram.hpp
---

## 問題

実行列 \(A\)、ベクトル \(b,c\) が与えられる。\(Ax\le b,\ x\ge0\) を満たす点で \(c^\top x\) を最大化する。

## API

`simplex_linear_program(A,b,c[,tolerance,max_pivots])`

\(m\) 本の不等式、\(n\) 個の非負変数。入力値は有限な `long double`。
`Optimal` では `value` と `x`、`Unbounded` では実行可能点 `x` と改善方向 `ray` を返す。
`Infeasible` は実行不能、`NumericalLimit` はピボット上限または非有限な中間演算など。
許容値は正規化した表に適用される。近似計算であり、悪条件の入力や許容値より小さい差について厳密な判定を保証しない。
\(P\) は実行したピボット数。最悪ピボット回数は指数的であり、整数制約は扱わない。

## 計算量

時間 \(O((P+1)(m+1)(n+1))\)、領域 \(O((m+1)(n+1))\)

## 使用例

~~~cpp
#include "daily/optimization/SimplexLinearProgram.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto r=eez::daily::simplex_linear_program({ {1,1},{1,0} },{4,2},{3,2});
    assert(r.status==eez::daily::LinearProgramStatus::Optimal && std::abs(r.value-10)<1e-12L);
}
~~~
