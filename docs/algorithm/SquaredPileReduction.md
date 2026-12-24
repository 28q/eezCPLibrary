---
title: 単位減算の予算内で二乗和を最小にする
documentation_of: ../../daily/algorithm/SquaredPileReduction.hpp
---

各手で正の山一つから 1 を取り去る。使える手数は $B$ 以下である。 残高の二乗和の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_squared_piles(piles,budget)`。結果が `uint64_t` に収まらなければ `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SquaredPileReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_squared_piles(A{5,3},3)==13);
}
~~~

## 正当性と計算量

値 $x>0$ を一つ減らす利得は $2x-1$。大きい値から順に天井を下げるのが最適。全山を $h$ 以下にする費用を調べ、予算で実現できる最小の整数天井を二分探索する。残った回数だけ天井上の山をさらに 1 ずつ減らす。

山数 $N$、最大値 $M$ として時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
