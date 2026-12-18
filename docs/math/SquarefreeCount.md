---
title: 平方因子を持たない整数の個数
documentation_of: ../../daily/math/SquarefreeCount.hpp
---

非負整数 $N$ に対して、$1$ 以上 $N$ 以下で平方因子を持たない整数の個数を求める。

## API

- `squarefree_count(n)`：$0\le N\le10^{18}$。範囲外は例外。
- 1は1個と数える。平方約数がある整数（4、9、12など）は除く。

## 計算量

メビウス関数の和を分割し、大きい引数のMertens値を小さい引数から再利用する。時間・格納は $O(N^{2/5}+1)$。

~~~cpp
#include "daily/math/SquarefreeCount.hpp"
#include <cassert>
int main() {
    assert(eez::daily::squarefree_count(10)==7 && eez::daily::squarefree_count(0)==0);
}
~~~
