---
title: 重み付き二乗誤差の単調回帰
documentation_of: ../../daily/optimization/IsotonicL2.hpp
---

## 問題

観測列 \(y_i\) と正の重み \(w_i\) が与えられる。単調な列 \(x_i\) のうち \(\sum_i w_i(x_i-y_i)^2\) を最小にするものを求める。

## API

`isotonic_l2(values[,weights,nondecreasing])`

入力は観測値と重みの `std::span<const long double>`。既定は非減少で、第三引数を偽にすると非増加。空の重み列は全要素の重み1を意味する。空の観測値には空の結果を返す。
`values` は当てはめた列、`blocks` は順に並んだ半開区間 `[begin,end)` と各区間の `value`。同じ平均の隣接ブロックもまとめる。二乗誤差そのものは返さない。
重みを明示した場合の長さ不一致、非有限な観測値、正の有限値でない重みは `std::invalid_argument`。最大重みで割った比が0になると `std::underflow_error`。結果は浮動小数点の近似で、丸め誤差の上界は保証しない。

## 計算量

時間・領域 \(O(N)\)

## 使用例

~~~cpp
#include "daily/optimization/IsotonicL2.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long double> y{3,1,4},w{1,3,1};
    const auto got=eez::daily::isotonic_l2(y,w);
    assert(std::abs(got.values[0]-1.5L)<1e-12L && got.values[0]==got.values[1]);
}
~~~
