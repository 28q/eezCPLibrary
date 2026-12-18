---
title: Walsh–Hadamard 変換・XOR 畳み込み
documentation_of: ../../daily/convolution/WalshHadamard.hpp
---

長さ $N=2^d$ の配列 $A,B$ に対し、$C_k=\sum_{i\oplus j=k}A_iB_j$ を求める。
添字の合成は通常の加算ではなくビット単位の XOR。

## API

- `walsh_hadamard(a)`：非正規化変換をその場で行う。2回適用すると元の $N$ 倍。
- `inverse_walsh_hadamard(a)`：変換後の値を $N$ で割って戻す。型に `inv()` があれば逆元を一度だけ求めて掛ける。
- `xor_convolution(a,b)`：2配列の XOR 畳み込みを返す。長さは同じ 2 のべき乗。空配列も受け付ける。
- 整数上では配列長 $N$ と必要な中間値が型に収まること。逆変換の入力には全成分が正確に割り切れるものを使う。
  剰余型の場合は $N$ が可逆であること（奇数法なら可）。

## 計算量

$O(N\log N)$ 回の演算。変換は追加 $O(1)$、畳み込みは $O(N)$ 領域。

~~~cpp
#include <cassert>
#include "daily/convolution/WalshHadamard.hpp"
int main() {
    auto c = eez::daily::xor_convolution(std::vector{1LL,2LL}, std::vector{3LL,4LL});
    assert((c == std::vector{11LL,10LL}));
}
~~~
