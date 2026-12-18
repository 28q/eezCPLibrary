---
title: Walsh–Hadamard 変換・XOR 畳み込み
documentation_of: ../../daily/convolution/WalshHadamard.hpp
---

長さ $N=2^d$ の配列 $A,B$ に対し、$C_k=\sum_{i\oplus j=k}A_iB_j$ を求める。
添字の合成は通常の加算ではなくビット単位の XOR。

## API

- `walsh_hadamard(a)`：非正規化変換をその場で行う。2回適用すると元の $N$ 倍。空配列は何もしない。空でない長さが2のべき乗でなければ `std::invalid_argument`。
- `inverse_walsh_hadamard(a)`：変換後の値を $N$ で割って戻す。`static_cast<T>(a.size())` に対して `inv()` が呼べるなら、その逆元を一度だけ求めて掛ける。それ以外は `/` で各成分を割る。
- `xor_convolution(a,b)`：2配列の XOR 畳み込みを返す。長さは同じで、2のべき乗または0。異なる長さは `std::invalid_argument`。
- 整数上では配列長 $N$ と必要な中間値が型に収まること。逆変換の入力には全成分が正確に割り切れるものを使う。
  剰余型で通常の逆変換を使うには $N$ が可逆であること。法が $2^B$ の場合は専用の XOR 畳み込み（`EvenModXorConvolution`）も参照。

## 計算量

$N\ge2$ で $O(N\log N)$ 回の演算。変換は作業領域 $O(1)$、畳み込みは $O(N)$ 領域。正規化に `inv()` を使う場合、その逆元計算1回は別。

~~~cpp
#include <cassert>
#include "daily/convolution/WalshHadamard.hpp"
int main() {
    auto c = eez::daily::xor_convolution(std::vector{1LL,2LL}, std::vector{3LL,4LL});
    assert((c == std::vector{11LL,10LL}));
}
~~~
