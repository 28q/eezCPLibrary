---
title: 有理数の k 乗根と二次拡大の平方根
documentation_of: ../../daily/math/QuadraticExtensionRoots.hpp
---

<!-- eez:problem-statement -->

## 問題

有理数と正の指数 $$k$$ が与えられる。その $$k$$ 乗根を有理数で表せるか判定し、表せる場合に一つ求める。
二次拡大の元に対しては、同じ拡大の中で表される平方根を求める。

## 制約（適用条件）

有理数版で負数を扱えるのは奇数指数の場合。二次拡大版では係数体の標数が 2 の場合や、係数体で $$D=0$$ となる場合は扱わない。

## API

- `rational_kth_root(x,k)`：`Rational64` の厳密な $$k$$ 乗根を一つ返す。なければ `nullopt`。
  $$k=0$$ は `invalid_argument`。
- `quadratic_sqrt(z,sqrt_f)`：係数の平方根を返す `sqrt_f(x)` を使い、
  `QuadraticExtension<F,D>` の平方根を `optional` で返す。

型の表し方は [QuadraticExtension](https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html)、
表現を選ぶときは [FieldExtension](https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html) を参照。

## 計算量

二次拡大の照会は、定数回の係数の根の照会と係数演算で行う。
有理数版では分子と分母に対する [整数 k 乗根](https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html)
を調べる。

~~~cpp
#include "daily/math/QuadraticExtensionRoots.hpp"
#include <cassert>

int main() {
    using R = eez::daily::Rational64;
    using Q = eez::daily::QuadraticExtension<R,2>;
    assert(eez::daily::rational_kth_root(R(-8,27),3) == R(-2,3));
    const auto x = Q(R(1),R(1)).square();
    const auto root = eez::daily::quadratic_sqrt(x);
    assert(root && root->square() == x);
}
~~~
