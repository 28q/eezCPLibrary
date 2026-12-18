---
title: 逆元の一括計算
documentation_of: ../../daily/math/BatchInverse.hpp
---

体、または零と単元だけからなる可換環の要素列 $(a_i)$ に対し、非零要素の逆元を一括して求める。
零の位置は零のまま返す。

## API

- `batch_inverse(a)`：同じ長さの `vector` を返す。非零の入力はすべて逆元をもつこと。
- 入力は `value_type`、`size()`、添字アクセスをもつ列。
- 型 `T` は `T{}` を零元、`T{1}` を単位元とする。`const T` に対して `inv()` を呼べるならそれを使い、それ以外では `T{1}/x` で逆元を計算する。通常の整数除算で任意の整数の逆元を求める API ではない。
  合成数を法にしても、非零の入力をすべて単元に限れば使える。

## 計算量

長さ $N$ に対し走査は $O(N)$、非零要素ごとに乗算3回、全体で逆元計算1回。出力を除く追加領域は $O(1)$。空列や全要素が零の場合も、単位元の逆元を一度計算する。
各要素を個別に除算する代わりに、非零要素の積だけを一度反転する。

~~~cpp
#include <cassert>
#include "daily/math/BatchInverse.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    using M = eez::daily::ntt998::mint;
    auto b = eez::daily::batch_inverse(std::vector<M>{2, 0, 4});
    assert(b[0] * 2 == 1 && b[1] == 0 && b[2] * 4 == 1);
}
~~~
