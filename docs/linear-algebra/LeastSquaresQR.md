---
title: QR 分解による最小二乗法
documentation_of: ../../daily/linear-algebra/LeastSquaresQR.hpp
---

## 問題

実行列 \(A\) と実ベクトル \(b\) が与えられる。残差ノルム \(\|Ax-b\|_2\) を最小化する近似解と、許容値に基づく数値ランクを求める。

## API

`eez::daily::least_squares_qr(A,b,tol)`

入力は `std::vector<std::vector<long double>>` と `std::vector<long double>` で、どちらも値渡し。独立にスケールをそろえ、列ピボット付き Householder 反射で上三角化する。
列の残りのノルムが最大初期列ノルムの `tol` 倍以下なら打ち切る。\(0\le\mathrm{tol}<1\)、既定値は `long double` の機械イプシロンの64倍。
`LeastSquaresResult` の `x`、`rank`、`residual_norm` を返す。
ランク落ち・劣決定では自由なピボット座標を 0 とし、最小ノルム解は保証しない。
数値ランクへの打ち切りで元の厳密な最適化問題とは異なる場合がある。残差は直交変換から求めた近似値。
行が0個なら列数も0とみなす。列数0・行数正なら `x` は空で残差ノルムは \(\|b\|_2\)。形状不一致・非有限入力・許容値違反は `std::invalid_argument`、解や残差の計算が非有限になれば `std::overflow_error`。

## 計算量

行数 \(M\)、列数 \(N\) がともに正なら時間 \(O(MN\min(M,N))\)、行列コピー込みの領域 \(O(MN)\)。列数0のときは右辺の検査とノルム計算に \(O(M)\)。

## 使用例

~~~cpp
#include "daily/linear-algebra/LeastSquaresQR.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto fit = eez::daily::least_squares_qr({ {1,0}, {1,1}, {1,2} }, {1,3,5});
    assert(fit.rank == 2 && std::abs(fit.x[1] - 2) < 1e-12L);
}
~~~
