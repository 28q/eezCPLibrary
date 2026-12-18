---
title: 代数方程式を満たす形式的冪級数
documentation_of: ../../daily/fps/ImplicitAlgebraicSeries.hpp
---

## 問題

係数が形式的冪級数の方程式 \(P(x,y)=0\) と定数項 \(y(0)\) が与えられる。条件を満たす \(y(x)\) の先頭 \(N\) 項を求める。

## API

`implicit_algebraic_series(fps,coeff,constant,n)`

`coeff[j]` が \(y^j\) の係数列。指定した定数項で解になっており、そこでの \(\partial P/\partial y\) が単元であることが必要。満たさない場合は例外。
小標数や合成数法でも、この条件と畳み込みの契約を満たせば使える。階乗や次数による除算はしない。
\(D\) は y の次数。畳み込み時間 \(M(N)\) は \(M(N)/N\) が非減少とする。

## 計算量

時間 \(O((D+1)M(N))\)、追加領域 \(O(N)\) と畳み込み領域。

## 使用例

~~~cpp
#include "daily/fps/ImplicitAlgebraicSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    using F=ntt::mint;
    eez::daily::FormalPowerSeries<F,decltype(&ntt::convolution)> fps(&ntt::convolution);
    const std::vector<std::vector<F>> p{ {-1}, {1}, {0,-1} };
    assert(eez::daily::implicit_algebraic_series(fps,p,F(1),5)==std::vector<F>({1,1,2,5,14}));
}
~~~
