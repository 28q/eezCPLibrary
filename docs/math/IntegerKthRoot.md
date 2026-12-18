---
title: 整数 k 乗根
documentation_of: ../../daily/math/IntegerKthRoot.hpp
---

非負整数 $x$ と正整数 $k$ に対して、$r^k\leq x$ を満たす最大の非負整数 $r$ を求める。

## API

- `eez::daily::integer_kth_root(x,k)`：`uint64_t` の入力値 $x$ と `unsigned` の指数 $k$ を受け取り、最大の $r$ を `uint64_t` で返す。負の整数を符号なし型へ暗黙に変換して渡さない。
  $k=0$ は `std::invalid_argument`。$k=1$ や $x=0,1$ なら $x$ を返す。有効な入力では定数式としても評価でき、浮動小数点演算は行わない。

## 計算量

判定時は、次の乗算が $x$ を超えるか先に除算で確認する。
ビット長を $B$ とする。$x\ge2$ で $k\ge B$ なら定数時間で1を返す。
それ以外では二分探索は $O(B/k)$ 回、1回の判定は $O(k)$。全体で $O(\log x)$ 時間、追加領域 $O(1)$。

~~~cpp
#include "daily/math/IntegerKthRoot.hpp"
static_assert(eez::daily::integer_kth_root(63, 3) == 3);
static_assert(eez::daily::integer_kth_root(64, 3) == 4);
int main() {}
~~~
