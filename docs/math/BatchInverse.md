---
title: 逆元の一括計算
documentation_of: ../../daily/math/BatchInverse.hpp
---

体の要素列 $(a_i)$ に対し、全要素の逆元を一括して求める。
零の位置は零のまま返す。

## API

- `batch_inverse(a)`：同じ長さの `vector` を返す。非零の入力はすべて逆元をもつこと。
- 入力は `value_type`、`size()`、添字アクセスをもつ列。
- 型は $0,1$、零との等値比較、乗算、逆元（`inv()` または除算）を備えた可換体または可換環。
  合成数を法にしても、非零の入力をすべて単元に限れば使える。

## 計算量

長さ $N$ に対し $O(N)$ 回の乗算と $1$ 回の除算、出力を除く追加領域は $O(1)$。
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
