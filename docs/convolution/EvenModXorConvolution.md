---
title: 2 の冪を法とする XOR 畳み込み
documentation_of: ../../daily/convolution/EvenModXorConvolution.hpp
---

## 問題

長さ \(N\) が等しい二つの係数列と \(B\) が与えられる。各組の積を添字の XOR ごとに集計し、\(2^B\) を法とした結果を求める。

## API

`xor_convolution_power_of_two(a,b,bits=64)`

入力は等長の二つの `uint64_t` 列。空入力は空、空でなければ \(N\) は 2 の冪。
ビット数は 0〜64。64 では符号なし 64 ビットの周回、0 では全て 0、長さ 1 は定数時間。
\(2^B\) では \(N\) の逆元を使えないため、\(2^{B+\log_2 N}\) 以上の作業精度を確保してから \(N\) で割る。

## 計算量

時間 \(O(N\log N)\)、領域 \(O(N)\)

## 使用例

~~~cpp
#include "daily/convolution/EvenModXorConvolution.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> a{7,4}, b{3,2};
    const std::vector<std::uint64_t> expected{5,2};
    assert(eez::daily::xor_convolution_power_of_two(a,b,3)==expected);
}
~~~
