---
title: 独立な K 組で差の最大値を最小にする
documentation_of: ../../daily/algorithm/PairDifferenceBottleneck.hpp
---

整数の多重集合から互いに重ならない $K$ 個の 2 要素組を作る。 各組内の絶対差の最大値を最小化する。

## API

名前空間は `eez::daily`。`minimum_pair_difference_cap(values,k)`。組めなければ `nullopt`。$K=0$ の値は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/PairDifferenceBottleneck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_pair_difference_cap(A{1,3,6,8,10},2)==2);
}
~~~

## 正当性と計算量

差の上限を仮定し整列する。残る最小値はその次と組めなければ誰とも組めない。組めるなら、この 2 個を組にしてよい。他の 2 相手と組んでいた場合、それらの差は最小側を使った元の組または次側を使った元の組の差以下となり組み直せる。この貪欲で最大組数が求まり、上限について二分探索する。

要素数 $N$、値の範囲幅 $V$ に対して時間 $O(N\log N+N\log V)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
