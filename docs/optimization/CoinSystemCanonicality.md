---
title: 硬貨の貪欲法が最適か判定
documentation_of: ../../daily/optimization/CoinSystemCanonicality.hpp
---

## 問題

額面 1 を含む硬貨の額面列が与えられる。大きな額面から取る貪欲法が任意の金額で最小枚数になるか判定し、失敗するなら反例を求める。

## API

`coin_greedy_counterexample(coins)`

入力は `span<const uint64_t>`。空ではなく、厳密降順、末尾は1、最大額面は $2^{63}$ 以下。条件に反すると `std::invalid_argument`。
各硬貨を無制限に使える。並べ替えや重複除去は行わない。
`nullopt` ならすべての金額で貪欲法が最適。それ以外では `amount` と、入力順に各額面を使う枚数 `greedy`, `better` を返す。
より少ない硬貨の構成を返すが、その金額や構成が最小という保証はしない。$$m$$ は額面の種類数。

参考: [Pearson, A Polynomial-time Algorithm for the Change-Making Problem](https://ecommons.cornell.edu/entities/publication/4546a9d5-f224-4503-82bf-5b6a088d65ac)。

## 計算量

時間 $$O(m^3)$$、領域 $$O(m)$$

## 使用例

~~~cpp
#include "daily/optimization/CoinSystemCanonicality.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> coins{4,3,1};
    const auto x=eez::daily::coin_greedy_counterexample(coins);
    assert(x && x->amount==6 && x->better[1]==2);
}
~~~
