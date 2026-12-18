---
title: ヤコビ記号・クロネッカー記号
documentation_of: ../../daily/math/QuadraticSymbol.hpp
---

整数 $a,n$ に対して、二次剰余に関する記号を $-1,0,1$ のいずれかで求める。
$n$ が奇素数ならヤコビ記号はルジャンドル記号に等しい。

## API

- `eez::daily::jacobi_symbol(a,n)`：分母の型は `std::uint64_t`。正の奇数を渡し、0または偶数は `std::invalid_argument`。負の分母を暗黙変換で渡さず、負数には `kronecker_symbol` を使う。分子は64ビットまでの標準整数型で、分母1なら常に1。
- `kronecker_symbol(a,n)`：ヤコビ記号を偶数・負数・零の分母にも拡張したもの。$a,n$ は符号付き64ビット全域。
  $n=0$ の場合は $|a|=1$ のときだけ1、それ以外は0。$n=-1$ の場合は $a<0$ なら $-1$、それ以外は1。
- 合成数の法では、ヤコビ記号が $1$ でも平方根の存在は保証されない。

## 計算量

分母の絶対値 $|n|\ge2$ に対して $O(\log|n|)$ 回の整数演算、追加領域は $O(1)$。
因数分解は不要。

~~~cpp
#include <cassert>
#include "daily/math/QuadraticSymbol.hpp"
int main() {
    assert(eez::daily::jacobi_symbol(2, 7) == 1);
    assert(eez::daily::jacobi_symbol(3, 7) == -1);
    assert(eez::daily::kronecker_symbol(3, 2) == -1);
}
~~~
