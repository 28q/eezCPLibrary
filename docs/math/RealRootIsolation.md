---
title: 整数係数多項式の実根分離
documentation_of: ../../daily/math/RealRootIsolation.hpp
---

整数係数多項式に対して全実根を分離し、各根の重複度を求める。また、有理数端点の半開区間内にある相異なる実根の個数を求める。 浮動小数点演算は使わない。

## API

- `eez::daily::RealRootIsolation<Int>(coefficients,degree_budget=256)`：係数は低次から並べます。
  Int は符号付きの厳密整数型です。途中の係数も収まる必要があるため、
  `boost::multiprecision::cpp_int` などを利用してください。
  高次の連続した0係数を取り除いて次数を決める。ゼロ多項式は `invalid_argument`、次数上限の超過は `length_error`。非零の定数は実根0個。
- `Rational{numerator,denominator}`：分母は正でなければなりません。
  `sign_at(x)` は元の多項式の符号を −1・0・1 で返します。
- `count(a,b)`：半開区間 (a,b] の相異なる実根数。重複度は合算しない。$a=b$ なら0。分母0以下や $a>b$ は `invalid_argument`。
- `isolate(precision=0,probe_budget=1000000,precision_budget=4096)`：
  全実根を昇順に返す。探索区間の指定は不要。
  各 `Root{left,right,multiplicity,exact}` は、幅が $2^{-\mathrm{precision}}$ 以下で相異なる実根を1個だけ含む $(\mathrm{left},\mathrm{right}]$。右端が根と確定した場合は `exact=true` で `left=right` の一点を表す。有理根をすべて厳密値として返すわけではない。
  精度上限・二分回数の予算を超えると `length_error`。

## 計算量

次数 $d>0$ で、前処理後の `sign_at` は $O(d)$、`count` は $O(d^2)$ 回の多倍長算術（有理数の正規化は別）。定数多項式は正規化を除けば定数回。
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
