---
title: Chebyshev 級数の補間・微分
documentation_of: ../../daily/math/ChebyshevSeries.hpp
---

## 問題

有限区間と実数値関数に対して、指定個数の Chebyshev 節点で補間する多項式の係数・評価値と、その微分を求める。

## API

- `ChebyshevSeries(a,b,coefficients)`: 有限な $a<b$ で $[a,b]$ を $[-1,1]$ に写す。半区間幅が浮動小数点で正とならない場合も不正な区間とする。
  値を $\sum_k c_k T_k(t)$ として保持する。係数が空ならゼロ多項式。
- `interpolate(a,b,N,f)`: $N\ge1$。第一種 Chebyshev 多項式の根を区間に写し、そこを補間する。
- `coefficients()` / `evaluate(x)` / `derivative()`: 係数列への定数参照、区間内の評価値、
  元の座標 $x$ で微分した新しい級数。端点は評価できる。区間外または NaN の評価は `std::out_of_range`。

計算型は `long double`。不正な区間、節点数0、非有限な入力係数・標本値は `std::invalid_argument`。補間後の係数が非有限なら `std::overflow_error`。評価時の中間値や近似誤差の上界は検査・返却しない。
微分は入力関数そのものではなく補間多項式の微分を返す。節点が丸めで重ならない精度の区間を使う（実装は重複を検査しない）。

## 計算量

$N$ 係数の補間 $O(N^2)$ と $N$ 回の関数評価、保存 $O(N)$。
評価と微分係数の構築は各 $O(N)$。
補間は節点上での Chebyshev 基底の離散直交性を使う。

## 使用例

~~~cpp
#include "daily/math/ChebyshevSeries.hpp"
#include <cassert>
#include <cmath>
int main() {
    auto q=eez::daily::ChebyshevSeries::interpolate(0,2,4,[](long double x){return x*x;});
    assert(std::abs(q.derivative().evaluate(1.5L)-3)<1e-12L);
}
~~~
