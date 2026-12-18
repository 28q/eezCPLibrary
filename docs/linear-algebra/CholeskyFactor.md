---
title: Cholesky 分解と階数 1 更新
documentation_of: ../../daily/linear-algebra/CholeskyFactor.hpp
---

## 問題

実対称正定値行列 \(A\) が与えられる。\(A=LL^\top\) の分解を作り、連立方程式や \(A\pm vv^\top\) の更新を処理する。

## API

`CholeskyFactor(A[,pivot_tolerance]), lower(), solve(b), log_determinant(), rank_one_change(v[,downdate])`

有限な `long double` の対称行列を渡す。`lower()` は下三角因子、`log_determinant()` は行列式の自然対数。
`rank_one_change` は既定で加算。減算で正のピボットが得られない場合や中間演算が非有限になる場合は偽を返し、元の因子を変更しない。
丸めを伴う近似計算。悪条件では失敗することがあり、厳密な正定値判定には使えない。

## 計算量

構築 \(O(n^3)\)、照会・更新 \(O(n^2)\)、領域 \(O(n^2)\)。

## 使用例

~~~cpp
#include "daily/linear-algebra/CholeskyFactor.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    eez::daily::CholeskyFactor c({ {1,0},{0,1} });
    assert(c.rank_one_change(std::vector<long double>{1,0}));
    const auto x=c.solve(std::vector<long double>{2,3});
    assert(std::abs(x[0]-1)<1e-12L && std::abs(x[1]-3)<1e-12L);
}
~~~
