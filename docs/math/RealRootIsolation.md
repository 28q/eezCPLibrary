---
title: 整数係数多項式の実根分離
documentation_of: ../../daily/math/RealRootIsolation.hpp
---

整数演算だけで、実根の個数・重複度と、互いに重ならない有理区間を求めます。

## API

- `RealRootIsolation<Int>(coefficients,degree_budget=256)`：係数は低次から並べます。
  Int は符号付きの厳密整数型です。途中の係数も収まる必要があるため、
  `boost::multiprecision::cpp_int` などを利用してください。
  ゼロ多項式は例外、非零の定数は実根0個です。
- `Rational{numerator,denominator}`：分母は正でなければなりません。
  `sign_at(x)` は元の多項式の符号を −1・0・1 で返します。
- `count(a,b)`：半開区間 (a,b] の相異なる実根数。重複度は合算しません。
- `isolate(precision=0,probe_budget=1000000,precision_budget=4096)`：
  実根を昇順に返します。各 `Root{left,right,multiplicity,exact}` は
  幅 2^−precision 以下の (left,right]、または `exact=true` のときは
  left=right で表す厳密根です。制限を超えると `length_error` を投げます。

## 計算量

次数を d とすると、前処理後の `sign_at` は O(d)、`count` は O(d²) 回の多倍長算術です（有理数の正規化は別）。
Sturm 列には高々 d+1 本の多項式があり、各多項式を O(d) 回の演算で評価できるためです。

平方因子を分解して重複度を区別し、符号を保つ擬除算で Sturm 列を作ります。
二分ごとに Sturm 列を有理点で評価します。ビット計算量は係数の大きさ、
根間の距離、精度に依存します。二分回数は明示的な予算で制限できます。

```cpp
#include <cassert>
#include <boost/multiprecision/cpp_int.hpp>
#include "daily/math/RealRootIsolation.hpp"
int main() {
    using Z=boost::multiprecision::cpp_int;
    const Z p[] = {1,-2,1};
    const eez::daily::RealRootIsolation<Z> roots(p);
    assert(roots.count({0,1},{1,1})==1);
    assert(roots.isolate()[0].multiplicity==2);
}
```

参考: [Sturm, Mémoire sur la résolution des équations numériques (1835)](https://pnp.mathematik.uni-stuttgart.de/igt/eiserm/enseignement/Sturm-memoire-transcrit.pdf)。
