---
title: 任意長の複素離散 Fourier 変換
documentation_of: ../../daily/convolution/FourierTransform.hpp
---

## 問題

複素係数列、または二つの実係数列が与えられる。離散 Fourier 変換・逆変換、または実係数の畳み込みを求める。

## API

`fft_power_of_two(span,inverse=false), discrete_fourier_transform(a,inverse=false), real_convolution(a,b)`

`std::complex<long double>` の近似計算。順変換は負の指数、逆変換は正の指数で長さで割る。
`fft_power_of_two` は 2 の冪長に限定。`discrete_fourier_transform` は任意長を受け付ける。空入力は空。
実畳み込みの $$N$$ は出力長。それ以外は入力長。整数結果への丸めや厳密性は保証しない。

## 計算量

時間 $$O(N\log N)$$、領域 $$O(N)$$。基数 2 のインプレース変換は追加領域 $$O(1)$$。

## 使用例

~~~cpp
#include "daily/convolution/FourierTransform.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<eez::daily::FourierComplex> a{1,2,3};
    const auto f=eez::daily::discrete_fourier_transform(a);
    assert(std::abs(f[0]-eez::daily::FourierComplex(6))<1e-12L);
}
~~~
