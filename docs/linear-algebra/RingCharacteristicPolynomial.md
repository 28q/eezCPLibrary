---
title: 可換環上の特性多項式
documentation_of: ../../daily/linear-algebra/RingCharacteristicPolynomial.hpp
---

可換環上の正方行列 $A$ に対して、特性多項式 $\det(xI-A)$ の係数を求める。

## API

- `ring_characteristic_polynomial<T>(n,a,zero,one)`：行優先の $n\times n$ 行列を `span<const T>` で受け取り、長さ $n+1$ の係数列を低次から返す。
  配列長が $n^2$ と一致しないか、$n^2$ が `size_t` に収まらなければ `std::invalid_argument`。
- 加減乗算のみを使う。法6の剰余環など、零因子を持つ環にも適用できる。
- 空行列の結果は `[one]`。与える `zero` と `one` は係数環の加法・乗法の単位元。整数型を使う場合は、中間値が型に収まる必要がある。

## 計算量

末尾主小行列を1行1列ずつ拡張し、$rB^kc$ の列から係数を更新する。$O(n^4)$ 環演算、入力を除き $O(n)$ 追加領域。体上で速度が必要なら `Hessenberg.hpp` の $O(n^3)$ 版を参照。

~~~cpp
#include "daily/linear-algebra/RingCharacteristicPolynomial.hpp"
#include <cassert>
int main() {
    long long a[]{1,2,3,4};
    auto p = eez::daily::ring_characteristic_polynomial<long long>(2,a,0,1);
    assert(p[0] == -2 && p[1] == -5 && p[2] == 1);
}
~~~
