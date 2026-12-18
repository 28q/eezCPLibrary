---
title: 前処理付き共役勾配法
documentation_of: ../../daily/linear-algebra/PreconditionedConjugateGradient.hpp
---

## 問題

実対称正定値行列のベクトル積と右辺 \(b\) が与えられる。連立一次方程式 \(Ax=b\) の近似解を求める。

## API

`conjugate_gradient(apply,b[,options,initial]), preconditioned_conjugate_gradient(apply,precondition,b[,options,initial])`

`apply(x)` は Ax、`precondition(x)` は正定値な逆前処理の作用を返す。どちらも span を受け取り、同じ長さの範囲を返す。無前処理版では恒等作用。
結果は `x`、再計算した `residual_norm`、更新回数と状態を持つ。状態は収束・反復上限・数値的破綻。
絶対許容値＋相対許容値×右辺のノルムで収束を判定する。一定間隔で残差を再計算して探索方向を再開できる。
\(I\) は更新回数、\(C,P\) は行列・前処理作用の時間。浮動小数点であり、非正定値や悪条件の入力の解は保証しない。

## 計算量

時間 \(O((I+1)(N+C+P))\)、追加領域 \(O(N)\)。

## 使用例

~~~cpp
#include "daily/linear-algebra/PreconditionedConjugateGradient.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long double> b{4,9};
    const auto r=eez::daily::conjugate_gradient([](auto x) {
        return std::vector<long double>{2*x[0],3*x[1]};
    },b);
    assert(r.status==eez::daily::ConjugateGradientStatus::Converged && std::abs(r.x[1]-3)<1e-9L);
}
~~~
