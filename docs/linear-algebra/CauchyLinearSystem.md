---
title: Cauchy 行列の連立方程式
documentation_of: ../../daily/linear-algebra/CauchyLinearSystem.hpp
---

## 問題

体の要素からなる長さ \\(N\\) の節点列 \\(x,y\\) と右辺 \\(b\\) に対して、
\\(A_{ij}=1/(x_i-y_j)\\) を係数とする連立方程式 \\(Az=b\\) を解く。
同じ節点列で複数の右辺を扱い、行列式や逆行列の成分も求める。
\\(x,y\\) の全 \\(2N\\) 要素は互いに異なること。

## API

- `CauchyLinearSystem<Field>(x,y)`: `vector<Field>` を2つ受け取り、節点を内部に所有する。要素数の不一致、節点の重複は std::invalid_argument。
- `size()` / `determinant()`: 行列の次数と行列式。空行列の行列式は 1。
- `solve(rhs)`: `span<const Field>` の右辺に対する一意な解を `vector<Field>` で返す。未知数の順は $y$ と同じ。右辺のサイズが不正なら std::invalid_argument。
- `inverse_entry(j,i)`: 逆行列の第 j 行・第 i 列。j は y の添字、i は x の添字。範囲外は std::out_of_range。

Field は厳密な体を使う。浮動小数点による悪条件の解消や、合成数を法とする一般の剰余環は対象外。

## 計算量

前計算・右辺ごとの求解ともに体演算 \\(O(N^2)\\)（除算は \\(O(N)\\) 回）。
行列式は計算済みの値を参照で返すため $O(1)$。逆行列の一成分は体演算 $O(1)$ で、除算を1回行う。保存・作業領域は $O(N)$。

\\(P_x(t)=\prod_i(t-x_i)\\)、\\(Q_y(t)=\prod_j(t-y_j)\\) とする。
\\(P(x_i)=b_iQ_y(x_i)\\) を補間する次数 \\(N-1\\) 以下の \\(P\\) を考えると、
部分分数の留数から \\(z_j=P(y_j)/Q'_y(y_j)\\)。
この補間式の節点重みだけを保存し、各行の分母の逆元を一回の除算でまとめて求める。

## 使用例

~~~cpp
#include "daily/linear-algebra/CauchyLinearSystem.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<998244353>;
    const eez::daily::CauchyLinearSystem<F> plan({0},{2});
    const std::vector<F> b{3};
    assert(plan.solve(b)==std::vector<F>{-6});
}
~~~
