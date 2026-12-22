---
title: 分割冪基底の級数演算
documentation_of: ../../daily/fps/DividedPowerSeries.hpp
---

分割冪基底 $x^{[n]}$ の係数列に対して、積・逆元・指数関数の先頭 $N$ 項を求める。

## API

- `divided_power_product<T>(a,b,n,zero,one)`：積の係数 $c_i=\sum_{j=0}^i\binom ij a_jb_{i-j}$。
- `divided_power_inverse<T>(a,n,zero,one,inv)`：定数項の逆元を使い、積が定数1となる級数を求める。`inv(a[0])` は逆元そのものを返す関数で、単元かどうかの検証は利用側の責任。
  $N>0$ で入力が空なら `std::invalid_argument`。
- `divided_power_exp<T>(a,n,zero,one)`：空入力は零級数として扱う。$N>0$ で定数項が0でなければ `std::invalid_argument`。定数項0のもとで、$$b'=a'b$$、$b_0=1$ を満たす級数を返す。
- 各入力は `span<const T>`。範囲外の係数は0とみなし、戻り値は長さ $N$。$N=0$ は定数項を検査せず、逆元も計算せずに空列を返す。
- 通常の $x^i$ の係数ではない。階乗が可逆でない可換環でも使える。

## 計算量

二項係数を Pascal の漸化式で更新し、$O(N^2)$ 環演算、$O(N)$ 領域。

~~~cpp
#include "daily/fps/DividedPowerSeries.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<2>;
    const std::vector<F> x{0,1};
    const auto p=eez::daily::divided_power_exp<F>(x,5,0,1);
    assert(p==std::vector<F>(5,1));
}
~~~
