---
title: 再始動付き GMRES
documentation_of: ../../daily/linear-algebra/RestartedGMRES.hpp
---

## 問題

実正方行列をベクトルに掛ける関数と右辺 \\(b\\) に対して、
\\(Ax=b\\) の近似解を求める。行列自体を保存せず、非対称行列にも使える。

## API

`restarted_gmres(apply,b,options,initial)`:
apply は長さ \\(N\\) の long double の span を受け取り、同じ長さの積ベクトルを `vector<long double>` で返す。
initial を省略するとゼロベクトルから始める。右辺と初期値は有限とする。

- GMRESOptions: restart（再始動幅、正、既定30）、max_iterations（Arnoldi の段数の上限、既定300）。
  反復上限を0にしても初期残差は検査する。空の系は行列積なしで収束扱い。
  relative_tolerance（\\([0,1)\\)）、absolute_tolerance（有限かつ非負）。
- GMRESResult: x、直接計算した残差ノルム residual_norm、
  Krylov 反復数 iterations、残差再計算も含めた行列積回数 applications。
- status: converged、iteration_limit、breakdown。収束は再計算した残差が
  $$\max(\mathrm{absolute\_tolerance},\mathrm{relative\_tolerance}\lVert b\rVert_2)$$ 以下の場合にのみ返す。
  breakdown は Krylov 基底が閉じた後の未収束、停滞、または非有限な中間値など。
  最初の残差を計算できない場合は `residual_norm` が正の無限大になる。
  途中の新しい試行で失敗した場合、`x` と `residual_norm` は最後に残差を計算できた解候補を表す。

不正な設定やベクトル長は std::invalid_argument。
全行列での収束は保証しない。小さい残差が解の小さい前進誤差を保証するものでもない。

## 計算量

$$M=\min(N,\mathrm{restart},\mathrm{max\_iterations})$$、実際の反復数を \\(I\\) とする。
行列ベクトル積を除く算術演算は $I>0$ で $O(INM)$、反復しない場合も残差の初期化に $O(N)$ 時間。作業領域は $O(NM)$（$M=0$ なら $O(N)$）。
行列積は初期残差・各 Arnoldi 段・各試行解の検査にそれぞれ必要。
空でない系で行列積を始めた場合、反復が0回でも行列積は1回あり、その後を含めて高々 $1+2I$ 回。
Krylov 基底は再直交化付き修正 Gram–Schmidt 法で作り、小さい最小二乗問題を Givens 回転で更新する。

## 使用例

~~~cpp
#include "daily/linear-algebra/RestartedGMRES.hpp"
#include <cassert>
#include <cmath>
int main() {
    const std::vector<long double> b{4,3};
    const auto r=eez::daily::restarted_gmres([](std::span<const long double> x) {
        return std::vector<long double>{2*x[0]+x[1],3*x[1]};
    },b);
    assert(r.status==eez::daily::GMRESStatus::converged);
    assert(std::abs(r.x[0]-1.5L)<1e-9L&&std::abs(r.x[1]-1)<1e-9L);
}
~~~
