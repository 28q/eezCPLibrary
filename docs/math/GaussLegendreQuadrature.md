---
title: Gauss–Legendre 求積
documentation_of: ../../daily/math/GaussLegendreQuadrature.hpp
---

## 問題

区間と実数値関数が与えられたとき、指定された点数の Gauss–Legendre 則で定積分を近似する。

## API

- `GaussLegendreQuadrature(Q)`: $1\le Q\le512$。
  範囲外は `std::invalid_argument`。正側の根が64反復以内に収束しないか範囲外なら `std::runtime_error`。
- `points()`: $[-1,1]$ 上の `(節点,重み)` の組を節点の昇順で保持した配列への定数参照を返す。
- `integrate(a,b,f)`: 有限の `long double` の端点を受け取る（非有限値は `std::invalid_argument`）。逆順の端点は向きを反転した符号付き積分で、コールバックの評価順も降順になる。
  端点が等しい場合は関数を呼ばずゼロを返す。

理論上は次数 $2Q-1$ 以下の多項式を正確に積分できるが、この実装は浮動小数点近似。
関数値と途中の和は有限とする。端点以外の非有限値は実装で個別に拒否しない。不連続点・特異点・振動に対する自動分割や誤差保証はない。

## 計算量

前計算 $O(Q^2)$、保存領域 $O(Q)$、端点が異なる積分一回につき関数評価 $Q$ 回と $O(Q)$ の重み付き加算。
漸化式と Newton 反復で Legendre 多項式の根を求め、対称な節点と重みを再利用する。

## 使用例

~~~cpp
#include "daily/math/GaussLegendreQuadrature.hpp"
#include <cassert>
#include <cmath>
int main() {
    const eez::daily::GaussLegendreQuadrature rule(4);
    const auto integral=rule.integrate(0,1,[](long double x){return x*x*x*x;});
    assert(std::abs(integral-0.2L)<1e-12L);
}
~~~
