---
title: 平方因子を持たない整数の個数
documentation_of: ../../daily/math/SquarefreeCount.hpp
---

非負整数の上限に対して、平方因子を持たない正整数の個数を求める。 対象は $1\le x\le N$。

## API

- `eez::daily::squarefree_count(n)`：`uint64_t` の $N$ を受け取り、個数を `uint64_t` で厳密に返す。$N>10^{18}$ なら `out_of_range`。
- $N=0$ なら0。1は平方因子を持たない。ある素数 $p$ の $p^2$ で割り切れる整数（4、9、12など）は除く。

## 計算量

数える個数は $\sum_{d=1}^{\lfloor\sqrt N\rfloor}\mu(d)\lfloor N/d^2\rfloor$。メビウス関数の和を分割し、大きい引数のMertens和を再利用する。
$N>0$ で時間・領域は $O(N^{2/5})$。$N=10^{18}$ の場合、メビウス値とその累積和の表だけで約76 MiB（これに素数列などが加わる）。

~~~cpp
#include "daily/math/SquarefreeCount.hpp"
#include <cassert>
int main() {
    assert(eez::daily::squarefree_count(10)==7 && eez::daily::squarefree_count(0)==0);
}
~~~
