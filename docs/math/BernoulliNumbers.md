---
title: Bernoulli 数と累乗和
documentation_of: ../../daily/math/BernoulliNumbers.hpp
---

## 問題

係数数 \(N\) が与えられる。母関数 \(x/(e^x-1)\) で定義される Bernoulli 数 \(B_0,\ldots,B_{N-1}\) を求める。

## API

`bernoulli_numbers<F>(N,inv), bernoulli_power_sum(n,k,table)`

体上で \(N!\) が零でない範囲で利用する。\(N=0\) は空列を返し、コールバックは呼ばない。`inv(p,N)` は通常の FPS 逆元の係数をちょうど N 個返す。
\(B_1=-1/2\)。`bernoulli_power_sum` の第1引数は非負整数 \(n\) を体に写した値で、\(0\le i<n\) の \(i^k\) の和を体の元として評価する。\(0^0=1\) とする。表は \(B_k\) を含み、\(1,\ldots,k+1\) が体で可逆であること。
\(I(N)\) は FPS 逆元の計算時間。

## 計算量

前処理は \(O(N)\) 回の演算と、\(N!\) による除算1回、FPS 反転 \(I(N)\)。照会は \(k\ge1\) で \(O(k)\) 回の演算（除算を含む）、\(k=0\) は定数回。追加領域 \(O(N)\) と FPS 反転の作業領域。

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
