---
title: Gauss–Legendre 求積
documentation_of: ../../daily/math/GaussLegendreQuadrature.hpp
---

## 問題

区間と実数値関数が与えられたとき、指定された点数の Gauss–Legendre 則で定積分を近似する。

## API

- `GaussLegendreQuadrature(Q)`: \\(1\le Q\le512\\)。
  範囲外は std::invalid_argument。根の反復が収束しなければ std::runtime_error。
- `points()`: \\([-1,1]\\) 上の節点と正の重みを節点順に返す。
- `integrate(a,b,f)`: 有限の端点を long double で受け取る。逆順の端点は符号付きの積分。
  端点が等しい場合は関数を呼ばずゼロを返す。

理論上は次数 \\(2Q-1\\) 以下の多項式を正確に積分できるが、この実装は浮動小数点近似。
関数値と途中の和は有限とする。不連続点・特異点・振動に対する自動分割や誤差保証はない。

## 計算量

前計算 \\(O(Q^2)\\)、保存領域 \\(O(Q)\\)、積分一回につき関数評価 \\(Q\\) 回。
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
