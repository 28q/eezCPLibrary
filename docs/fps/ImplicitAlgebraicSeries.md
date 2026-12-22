---
title: 代数方程式を満たす形式的冪級数
documentation_of: ../../daily/fps/ImplicitAlgebraicSeries.hpp
---

## 問題

係数が形式的冪級数の方程式 $$P(x,y)=0$$ と定数項 $$y(0)$$ が与えられる。条件を満たす $$y(x)$$ の先頭 $$N$$ 項を求める。

## API

`eez::daily::implicit_algebraic_series(fps,coeff,constant,n)`

`fps` は `FormalPowerSeries` の演算オブジェクト。`coeff[j]` は $$y^j$$ の係数となる $$x$$ の級数を低次順に並べたもの（省略係数は0）。精度0なら検査せず空列を返す。精度が正なら $$P(0,\mathrm{constant})=0$$ を要求し、違反は `std::invalid_argument`。$$\partial P/\partial y(0,\mathrm{constant})$$ が単元であることも必要で、非単元は逆元計算のエラーとなる。
小標数や合成数法でも、この単元条件と畳み込みの契約を満たせば使える。階乗や次数による除算はしない。指定定数でこの条件を満たす解は一意。単元でない場合に解が存在しないと述べるものではなく、その設定は対象外。
$D$ は $y$ の係数として渡した級数の個数。畳み込み時間 $$M(N)$$ は $$M(N)/N$$ が非減少とする。

## 計算量

精度 $N>0$ で時間 $O(DM(N))$、追加領域 $O(N)$ と畳み込み領域。$N=0$ は定数。係数型の逆元コストは別で、精度倍化ごとに定数回の逆元を使う。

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
