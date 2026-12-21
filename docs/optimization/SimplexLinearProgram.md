---
title: 線形計画の二段階シンプレックス法
documentation_of: ../../daily/optimization/SimplexLinearProgram.hpp
---

## 問題

実行列 \(A\)、ベクトル \(b,c\) が与えられる。\(Ax\le b,\ x\ge0\) を満たす点で \(c^\top x\) を最大化する。

## API

`simplex_linear_program(A,b,c[,tolerance,max_pivots])`

\(m\) 本の不等式、\(n\) 個の非負変数。入力値は有限な `long double`。$A$ は $m$ 行 $n$ 列、$b$ は長さ $m$、$c$ は長さ $n$。寸法不一致、非有限な係数、$0<\texttt{tolerance}<1$ に反する指定は `std::invalid_argument`。
`Optimal` では `value` と最適点 `x`、`Unbounded` では実行可能点 `x` と改善方向 `ray` を返す。後者では `value` は無限大ではなく未使用。
`Infeasible` は実行不能、`NumericalLimit` はピボット上限または非有限な中間演算などで結論に達しなかった状態。この2つでは `x,ray` は空。ピボット上限 $0$ も指定でき、ピボット不要なら結論が出る。
許容値は正規化した表に適用される。近似計算であり、悪条件の入力や許容値より小さい差について厳密な判定を保証しない。
\(P\) は実行したピボット数。最悪ピボット回数は指数的であり、整数制約は扱わない。

## 計算量

初期化と一回のピボットは、それぞれ単体表の要素数に比例する。表の要素数は $O((m+1)(n+1))$ で、その分の領域を使う。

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
