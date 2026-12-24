---
title: 和が 2 の冪になる正整数ペアを最大化する
documentation_of: ../../daily/algorithm/DyadicSumPairs.hpp
---

正整数から 2 要素ずつ取り、その和が 2 の冪であるペアのみを消せる。 可能な最大消去ペア数を求める。

## API

名前空間は `eez::daily`。`maximum_dyadic_sum_pairs(values)`。0 を含む場合は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DyadicSumPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_dyadic_sum_pairs(A{1,3,3,5})==2);
}
~~~

## 正当性と計算量

残る最大値 $x$ は $x$ より大きく $2x$ 以下の唯一の二冪との補数 $y$ としか組めない。$x\ne y$ なら、このペアを使わない最適解も $y$ の元の相手を $x$ に交換できる。$x=y$ は $x$ 同士を可能な限り組む。これをまとめて降順に行う。

要素数 $N$、異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
