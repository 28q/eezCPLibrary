---
title: Bernoulli 数と累乗和
documentation_of: //daily/math/BernoulliNumbers.hpp
---

## 問題

係数数 \(N\) が与えられる。母関数 \(x/(e^x-1)\) で定義される Bernoulli 数 \(B_0,\ldots,B_{N-1}\) を求める。

## API

`bernoulli_numbers<F>(N,inv), bernoulli_power_sum(n,k,table)`

体の演算を想定する。\(N!\) が 0 でない範囲で利用する。`inv(p,N)` は通常の FPS 逆元の係数をちょうど N 個返す。
\(B_1=-1/2\)。`bernoulli_power_sum` は \(0\le i<n\) の \(i^k\) を足す。\(0^0=1\) とする。
\(I(N)\) は FPS 逆元の計算時間。

## 計算量

前処理 \(O(N+I(N))\)、照会 \(O(k+1)\)。追加領域 \(O(N)\) と FPS 反転の領域。

## 使用例

~~~cpp
#include "daily/math/BernoulliNumbers.hpp"
#include "daily/fps/fps998.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=fps998::mint;
    const auto b=bernoulli_numbers<F>(5,[](const auto& v,std::size_t n) { return fps998::inv(v,n); });
    assert(bernoulli_power_sum(F(5),2,b)==F(30));
}
~~~
