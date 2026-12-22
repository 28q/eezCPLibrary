---
title: 998244353 の畳み込み（daily）
documentation_of: ../../daily/convolution/ntt998.hpp
---

2つの係数列に対して、多項式積の全係数を法 $998244353$ で求める。

## API

名前空間は `eez::daily::ntt998`。

- `convolution(a,b)`：`std::span<const mint>` を2つ受け取り、`std::vector<mint>` を返す。
  `mint` には64ビット以下の整数から代入でき、`val()` で $[0,998244353)$ の整数を取り出せる。
- `convolution_mod(a,b)`：各要素が64ビット以下の整数である `std::vector` を2つ受け取り、係数を `std::vector<int>` で返す。
  負の入力も法で還元する。
- `square(a)`：同じ `mint` 列どうしの積。畳み込みも二乗も、片方が空なら空列を返す。
- 両方が非空なら結果長は $$L=\lvert a\rvert+\lvert b\rvert-1$$。$$L>2^{23}$$ には `length_error`。

## 計算量

$L\ge2$ では $O(L\log L)$ 時間と $O(L)$ 追加領域。$L=1$ は定数。
短い方の長さが32以下なら素朴な積を使い、時間は $O(|a|\,|b|)$。
空入力時の `convolution` は定数時間だが、`convolution_mod` は空の判定前に入力の型変換を行うため、時間・領域ともに入力長の合計に比例する。

~~~cpp
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    const std::vector<int> a{-1, 2};
    const std::vector<unsigned> b{3, 4};
    const auto c = eez::daily::ntt998::convolution_mod(a, b);
    assert((c == std::vector<int>{998244350, 2, 8}));
}
~~~
