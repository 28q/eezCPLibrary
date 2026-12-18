---
title: QR 分解による最小二乗法
documentation_of: //daily/linear-algebra/LeastSquaresQR.hpp
---

## 問題

実行列 \(A\) と実ベクトル \(b\) が与えられる。残差のノルム \(\|Ax-b\|_2\) が小さい解と、数値ランクを求める。

## API

`least_squares_qr(A,b,tol)`

列ピボットを選びながら Householder 反射で上三角化する。
列の残りのノルムが最大初期列ノルムの `tol` 倍以下なら打ち切る。
`LeastSquaresResult` の `x`、`rank`、`residual_norm` を返す。
ランク落ち・劣決定では自由なピボット座標を 0 とし、最小ノルム解は保証しない。
数値ランクへの打ち切りで元の厳密な最適化問題とは異なる場合がある。残差は直交変換から求めた近似値。
空の行列は列数 0 とみなす。非有限値・行長不一致・負または 1 以上の許容値を拒否する。

## 計算量

時間 \(O(m+n+mn\min(m,n))\)、メモリ \(O(mn+m+n)\)。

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
