---
title: 任意の 32 ビット固定法の畳み込み
documentation_of: ../../daily/convolution/ArbitraryModConvolution.hpp
---

## 問題

整数列 a, b が与えられる。各 k について $\\sum_{i+j=k} a_i b_j$ を指定した法で求める。法は素数・合成数のどちらでもよい。

## API

`eez::daily::convolution_any_mod<M>(a,b)`。入力は `ModInt<M>` の span 2 本で、vector をそのまま渡せる。M は 2 以上 $2^{32}-1$ 以下のコンパイル時定数。
片方が空なら空列。両方非空なら末尾の零を含む全長の vector を返す。
出力長の上限は $2^{23}$。

## 計算量

出力長を L として $O(L\\log L)$ 時間、$O(L)$ 追加領域。
短い側の長さが 32 以下なら直接積。法が 998244353、469762049、167772161 のいずれかならその法で NTT を行う。その他はこの 3 法の剰余を使う。
各係数に寄与する項数は最大 $2^{22}$ で、標準代表元で積和を計算しても 3 法の積より小さい。復元時は最初の 2 法の積までを 64 ビットで保持し、最上位の寄与を指定法で加える。

## 使用例

~~~cpp
#include "daily/convolution/ArbitraryModConvolution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using V=std::vector<ModInt<12>>;
    V a{1,7}, b{3,2};
    assert(convolution_any_mod<12>(a,b)==V({3,11,2}));
}
~~~
