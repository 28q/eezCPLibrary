---
title: 有限差分による多項式の区間和
documentation_of: ../../daily/math/FiniteDifferenceSum.hpp
---

多項式 $f$ の連続する値 $f(0),\ldots,f(D)$ に対して、$\sum_{l\le i<r} f(i)$ を求める。
$f$ の次数は $D$ 以下で、$r$ は標本の範囲を超えてよい。

## API

- `FiniteDifferenceSum(samples)`：添字0から連続する標本を `std::vector<T>` で渡し、順方向差分を前計算する。
- `prefix(n)`：$0$ 以上 $n$ 未満での和。
- `sum(l,r)`：半開区間 $[l,r)$ での和。$0\le l\le r$。境界は `std::uint64_t`。$l>r$ では `std::invalid_argument`。
- `differences()`：$\Delta^j f(0)$ を $j$ の昇順に保持した配列を参照で返す。
- 標本が空なら全クエリの答えは0。標本数を $N$ とすると $N!$ が体で可逆であること。標数 $p>0$ の体なら $N<p$。
  体の型は既定構築を零元とし、`T{1}`、整数の `T` への変換、加減乗算、逆元（`inv()` または除算）を提供する。特に大きな端点を使うときは `std::uint64_t` からの変換を確認する。

## 計算量

前計算は $O(N^2)$ 回の体演算と逆元計算1回、格納領域 $O(N)$。 `prefix(n)` が見る差分は $\min(N,n)$ 項。区間和は前置和2回で、照会あたり高々 $O(N)$ 回の演算。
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
