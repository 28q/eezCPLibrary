---
title: 行列を保存しない最小二乗法 LSQR
documentation_of: ../../daily/linear-algebra/MatrixFreeLSQR.hpp
---

## 問題

実行列 \\(A\\) と転置 \\(A^\mathsf{T}\\) の行列ベクトル積、右辺 \\(b\\) に対して、
$$\lVert Ax-b\rVert_2$$ を最小化する近似解を求める。
行列は長方形でもよく、\\(Ax=b\\) に厳密な解がなくても使える。

## API

`matrix_free_lsqr(apply,transpose,b,columns,options,initial)`:
apply と transpose は long double の span を受け取り、\\(Ax\\) と \\(A^\mathsf{T}y\\) のベクトルを返す。
initial を省略した場合はゼロから開始する。不正な長さや設定・非有限の入力は std::invalid_argument。

- LSQROptions: 最大反復数 max_iterations、直接残差の検査間隔 residual_refresh、
  相対許容誤差 relative_tolerance、残差の絶対許容誤差 absolute_residual と
  正規方程式残差の absolute_normal_residual。
- LSQRResult は x、直接評価した $$\lVert b-Ax\rVert_2$$ と $$\lVert A^\mathsf{T}(b-Ax)\rVert_2$$、
  反復数と二種類の行列ベクトル積回数を返す。
- status は residual_tolerance、stationary、iteration_limit、breakdown。
  最初の二つは、直接再計算した残差または正規方程式残差が許容内に入った状態。

残差の閾値は絶対許容誤差と $$\mathrm{relative\_tolerance}\lVert b\rVert_2$$ の大きい方。
正規方程式残差は同様に、相対誤差の基準として初期の正規方程式残差を使う。
不整合な系では、解が最小二乗の停留点に近くても通常の残差はゼロにならない。
すべての条件数での収束や最小ノルムの解の保証はない。行列や正規方程式そのものは構築しない。

## 計算量

行数を $M$、列数を $N$ とする。行列ベクトル積を除き、初期化と各反復はそれぞれ $O(M+N)$ 時間、作業領域は $O(M+N)$。
各反復は Golub–Kahan 双対角化と Givens 回転で更新し、必要な段階で直接残差を検査する。

[Paige・Saunders の LSQR 論文](https://web.stanford.edu/group/SOL/software/lsqr/lsqr-toms82a.pdf) に基づく。

## 使用例

~~~cpp
#include "daily/linear-algebra/MatrixFreeLSQR.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const std::vector<long double> b{3,5};
    const auto a=[](std::span<const long double> x){return std::vector<long double>{x[0],x[0]};};
    const auto at=[](std::span<const long double> y){return std::vector<long double>{y[0]+y[1]};};
    const auto r=matrix_free_lsqr(a,at,b,1);
    assert(r.status==LSQRStatus::stationary&&std::abs(r.x[0]-4)<1e-12L);
}
~~~
