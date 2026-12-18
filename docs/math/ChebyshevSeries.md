---
title: Chebyshev 級数の補間・微分
documentation_of: ../../daily/math/ChebyshevSeries.hpp
---

## 問題

有限区間上の実数値関数を指定点数で評価し、Chebyshev 基底で補間した多項式とその微分を求める。

## API

- `ChebyshevSeries(a,b,coefficients)`: 有限な \\(a<b\\) で \\([a,b]\\) を \\([-1,1]\\) に写す。
  値を \\(\sum_k c_k T_k(t)\\) として保持する。係数が空ならゼロ多項式。
- `interpolate(a,b,N,f)`: \\(N\ge1\\)。第一種 Chebyshev 多項式の根を区間に写し、そこを補間する。
- `coefficients()` / `evaluate(x)` / `derivative()`: 係数列、区間内の評価値、
  元の座標 \\(x\\) で微分した新しい級数。区間外の評価は std::out_of_range。

計算は long double。標本値と係数は有限であること。既知の数値誤差・近似誤差の上界は返さない。
微分は入力関数そのものではなく補間多項式の微分を返す。節点が丸めで重ならない精度の区間を使う。

## 計算量

\\(N\\) 係数の補間 \\(O(N^2)\\) と \\(N\\) 回の関数評価、保存 \\(O(N)\\)。
評価と微分係数の構築は各 \\(O(N)\\)。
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
