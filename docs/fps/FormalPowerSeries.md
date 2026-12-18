---
title: 形式的冪級数の逆元・対数・指数・冪・平方根
documentation_of: ../../daily/fps/FormalPowerSeries.hpp
---

## 問題

係数列と必要な長さ \(N\) が与えられる。指定した形式的冪級数の演算結果を \(x^N\) 未満の係数で求める。

## API

`FormalPowerSeries<F,Conv>(conv), multiply, inverse, logarithm, exponential, power, square_root`

未入力の係数は 0。各 API に必要な係数数を渡す。畳み込み関数は係数 span を 2 個受け取り、通常の積の係数 vector を返す。
`inverse` は単元の定数項、`logarithm` は定数項 1、`exponential` は定数項 0 が必要。
対数・指数・`power` は必要精度未満の正整数が単元であることが必要。冪は非負の整数指数で、0 乗は 1。非自明な冪では先頭非零係数が単元であることが必要。
`square_root` はスカラー平方根を返すコールバックを取る。2 と先頭係数の平方根が単元となる場合に使える。奇数次数や平方根なしは `nullopt`。
\(M(N)\) は長さ \(N\) の畳み込み時間。\(M(N)/N\) が非減少のときの計算量で、冪の先頭定数の累乗には別途 \(O(\log(k+2))\) 環演算。

## 計算量

時間 \(O(M(N))\)、補助領域 \(O(N)\) と畳み込み領域。

## 使用例

~~~cpp
#include "daily/fps/FormalPowerSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    eez::daily::FormalPowerSeries<ntt::mint,decltype(&ntt::convolution)> fps(&ntt::convolution);
    const std::vector<ntt::mint> a{1,1};
    assert(fps.power(a,3,4)==std::vector<ntt::mint>({1,3,3,1}));
}
~~~
