---
title: 拡張ユークリッド互除法と逆元
documentation_of: ../../daily/math/ExtendedGcd.hpp
---

整数 $a,b$ に対して、最大公約数 $g$ と $ax+by=g$ を満たす整数 $x,y$ を求める。
また、整数 $a$ と正の法 $m$ に対して、逆元が存在すればその代表元を求める。

## API

- `eez::daily::extended_gcd(a,b)`：`{gcd,x,y}` を返す。$g\geq 0$。入力は `int64_t`。`INT64_MIN` を渡すと `invalid_argument`。
  $(a,b)=(0,0)$ のときは $(g,x,y)=(0,1,0)$。
- `eez::daily::modular_inverse(a,m)`：$ax\equiv1\pmod m$ を満たす $[0,m)$ の代表元。$\gcd(a,m)\ne1$ なら `std::nullopt`。
  法 $m$ は正の `int64_t`。0以下は `invalid_argument`。$a$ は法で正規化してから計算するので `INT64_MIN` も使える。$m=1$ の結果は $0$。

## 計算量

拡張互除法は最大絶対値 $A\ge2$ で $O(\log A)$ 時間。逆元は法 $m\ge2$ に対して $O(\log m)$ 時間。$A\le1$、$m=1$ はそれぞれ定数時間。追加領域はいずれも $O(1)$。

~~~cpp
#include <cassert>
#include "daily/math/ExtendedGcd.hpp"
int main() {
    const auto [g, x, y] = eez::daily::extended_gcd(-12, 18);
    assert(g == 6 && -12*x + 18*y == g);
    assert(eez::daily::modular_inverse(3, 17) == 6);
}
~~~
