---
title: Nelder–Mead 法
documentation_of: ../../daily/optimization/NelderMead.hpp
---

## 問題

実数空間の目的関数 \(f:\mathbb R^N\to\mathbb R\) と、
初期単体をなす \(N+1\) 個の点が与えられる。
微分を使わず、目的値が小さい点を近似的に求める。

反射・拡大・収縮・縮小で単体を動かす局所探索であり、
大域最適性も停留点への収束も保証しない。

## API

- `nelder_mead(simplex,f,x_tol,f_tol,iterations)`:
  `simplex` は \((N+1)\times N\) の `vector<vector<Real>>`、
  \(N\ge1\)。初期点はアフィン独立になるように選ぶ（検査しない）。
  `f(span<const Real>)` は同じ点に同じ値を返す関数とする。
- 戻り値の `point, value` は最終単体の最良点と目的値。
  `iterations, evaluations` は実行した単体更新数と関数呼び出し数。
- 最良点から単体の全頂点までの \(L^\infty\) 距離が `x_tol` 以下、
  かつ最悪点と最良点の目的値の差が `f_tol` 以下なら `converged=true`。
  それ以外では更新予算を使い切って止まる。許容誤差は有限・非負。
- 初期点とその目的値はすべて有限とする。不正な入力は `std::invalid_argument`。
  探索中の非有限な点は目的関数を呼ばず、非有限な目的値と同様に \(+\infty\) 扱い。

## 計算量

目的関数の1回の評価時間を \(C_f\)、更新回数を \(I\) とすると、
最悪時間 \(O((I+1)(N^2+NC_f))\)、空間 \(O(N^2)\)。

## 使用例

~~~cpp
#include "daily/optimization/NelderMead.hpp"
#include <cassert>
#include <span>

int main() {
    auto f=[](std::span<const double> x) {
        const auto a=x[0]-3, b=x[1]+2;
        return a*a + 2*b*b;
    };
    auto r=eez::daily::nelder_mead<double>({ {0,0},{1,0},{0,1}},f,1e-8,1e-10,500);
    assert(r.converged && r.value < 1e-12);
}
~~~
