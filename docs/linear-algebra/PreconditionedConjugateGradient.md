---
title: 前処理付き共役勾配法
documentation_of: ../../daily/linear-algebra/PreconditionedConjugateGradient.hpp
---

## 問題

実対称正定値行列のベクトル積と右辺 \(b\) が与えられる。連立一次方程式 \(Ax=b\) の近似解を求める。

## API

`conjugate_gradient(apply,b[,options,initial]), preconditioned_conjugate_gradient(apply,precondition,b[,options,initial])`

`apply(x)` は Ax、`precondition(x)` は対称正定値な逆前処理の作用（前処理行列を \(M\) とすれば \(M^{-1}x\)）を返す。どちらも `std::span<const long double>` を受け取り、同じ長さで添字アクセス可能な結果を返す。無前処理版では恒等作用。
結果の `x` と `iterations` は最後に得られた近似解と完了した更新回数。`residual_norm` は返却前に \(b-Ax\) から再計算する（非有限なら破綻）。`status` は `Converged`、`IterationLimit`、`Breakdown`。初期値の空 span は零ベクトル。空の問題はコールバックを呼ばず収束を返す。
絶対許容値＋相対許容値×右辺のノルムで収束を判定する。`residual_refresh` は既定64で、0は定期再計算を無効化する。収束候補の確認と返却前の再計算は0でも行う。`max_iterations=0` では更新しない。形状・許容値・入力の有限性・コールバック出力の長さが不正なら `std::invalid_argument`。
\(I\) は更新回数、\(C,P\) は行列・前処理作用の時間。浮動小数点であり、非正定値や悪条件の入力の解は保証しない。

## 計算量

最終残差と初期状態の検査を含め、時間 \(O((I+1)(N+C+P))\)、追加領域 \(O(N)\)（コールバック内の領域は別）。\(I=0\) でも残差の評価があり得る。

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
