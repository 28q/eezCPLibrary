---
title: 固定法の剰余型
documentation_of: ../../daily/math/ModInt.hpp
---

固定した法 $P$ に対して、加算・減算・乗算・累乗の結果を剰余で求める。
除算は割る値が法と互いに素な場合に使える。

## API

- `ModInt<P>`：整数から変換できる。法 $2\le P<2^{32}$ はコンパイル時定数で、合成数も可。
- `value()`・`modulus()`：$[0,P)$ の剰余・法を返す。入力ストリームは符号付き64ビット整数を読む。
- `+`・`-`・`*`・`/`、各複合代入、等値比較、単項マイナス、ストリーム入出力。
- `pow(k)`：符号なし64ビット指数で累乗。$k=0$ は $1$。
- `inv()`：逆元。逆元なしのとき、`/` と同様に `std::domain_error`。

## 計算量

加減乗算は $O(1)$、逆元・除算は $O(\log P)$、累乗は指数 $k\geq 2$ で $O(\log k)$。

~~~cpp
#include <cassert>
#include "daily/math/ModInt.hpp"
int main() {
    using M = eez::daily::ModInt<17>;
    assert(M(-3) + 8 == 5 && M(3).pow(4) == 13);
    assert(M(4) / 3 == 7);
}
~~~
