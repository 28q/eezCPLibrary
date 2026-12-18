---
title: 有限差分による多項式の区間和
documentation_of: ../../daily/math/FiniteDifferenceSum.hpp
---

多項式 $f$ の連続する値 $f(0),\ldots,f(D)$ に対して、$\sum_{l\le i<r} f(i)$ を求める。
$f$ の次数は $D$ 以下で、$r$ は標本の範囲を超えてよい。

## API

- `FiniteDifferenceSum(samples)`：順方向差分を前計算する。
- `prefix(n)`：$0$ 以上 $n$ 未満での和。
- `sum(l,r)`：半開区間 $[l,r)$ での和。$0\le l\le r$。境界は符号なし64ビット。
- `differences()`：$\Delta^j f(0)$ を $j$ の昇順に保持した配列を参照で返す。
- 標本が空なら零多項式。正の標数 $p$ の体では標本数が $p$ 未満であること。
  体の型は $0,1$、整数からの変換、加減乗算、逆元（`inv()` または除算）を提供する。

## 計算量

標本数 $N$ で前計算 $O(N^2)$ 演算・$O(N)$ 領域、照会1回 $O(N)$ 演算。
基底 $\binom{i}{j}$ の前置和が $\binom{n}{j+1}$ になることを使う。

~~~cpp
#include <cassert>
#include "daily/math/FiniteDifferenceSum.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    using M = eez::daily::ntt998::mint;
    const eez::daily::FiniteDifferenceSum f(std::vector<M>{0,1,4}); // f(i)=i*i
    assert(f.prefix(5) == 30);
    assert(f.sum(2,5) == 29);
}
~~~
