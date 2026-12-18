---
title: 拡張ユークリッド互除法と逆元
documentation_of: ../../daily/math/ExtendedGcd.hpp
---

整数 $a,b$ に対して、最大公約数 $g$ と $ax+by=g$ を満たす整数 $x,y$ を求める。
法 $m$ における逆元の存在判定にも使える。

## API

- `extended_gcd(a,b)`：`{gcd,x,y}` を返す。$g\geq 0$。入力には符号付き64ビットの最小値を使えない。
  $(a,b)=(0,0)$ のときは $(g,x,y)=(0,1,0)$。
- `modular_inverse(a,m)`：逆元の $[0,m)$ の代表元。存在しなければ `std::nullopt`。
  $m$ は正で、$a$ は符号付き64ビット全域。$m=1$ の結果は $0$。

## 計算量

反復回数は入力の桁数に比例し、追加領域は $O(1)$。

~~~cpp
#include <cassert>
#include "daily/math/ExtendedGcd.hpp"
int main() {
    const auto [g, x, y] = eez::daily::extended_gcd(-12, 18);
    assert(g == 6 && -12*x + 18*y == g);
    assert(eez::daily::modular_inverse(3, 17) == 6);
}
~~~
