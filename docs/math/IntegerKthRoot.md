---
title: 整数 k 乗根
documentation_of: ../../daily/math/IntegerKthRoot.hpp
---

非負整数 $x$ と正整数 $k$ に対して、$r^k\leq x$ を満たす最大の非負整数 $r$ を求める。

## API

- `integer_kth_root(x,k)`：符号なし64ビット整数 $x$ の $k$ 乗根の床を返す。
  $k=0$ は `std::invalid_argument`。浮動小数点演算は行わない。

## 計算量

判定時は、次の乗算が $x$ を超えるか先に除算で確認する。
探索幅のビット数は $O((\log x)/k)$。$x\geq 2$ で全体は $O(\log x)$ 時間、$O(1)$ 追加領域。

~~~cpp
#include "daily/math/IntegerKthRoot.hpp"
static_assert(eez::daily::integer_kth_root(63, 3) == 3);
static_assert(eez::daily::integer_kth_root(64, 3) == 4);
int main() {}
~~~
