---
title: 複数の山から先頭側だけを合計ちょうど K 個取って得点を最大化する
documentation_of: ../../daily/algorithm/OrderedPilePrefixAllocation.hpp
---

各山に上から順に整数の価値が並ぶ。山の先頭から一個ずつ、全体でちょうど $K$ 個を取るときの最大得点を求める。

## API

`eez::daily::ordered_pile_prefix_allocation(piles, k)`

最大得点、または総個数不足なら `nullopt`。選択順違いは区別しない。 負の価値を許す。負の個数は `invalid_argument`。山数および要求個数の上限はどちらも INT_MAX/2。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 山数 $N$、各山で考慮する長さ $D_i=\min(K,|P_i|)$ として時間 $O((N+\sum_i D_i)(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPilePrefixAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=ordered_pile_prefix_allocation({ {1,100,3},{7,8,9} },2); assert(s && *s==101);
}
~~~

## 成立する理由

各山から取り得る内容はその接頭辞に限る。既に処理した山から取った総数ごとに最良得点を持ち、新しい山の接頭辞長を全列挙して合成する。未到達状態を別扱いするので負得点でも個数不足を混同しない。

**関連問題：** [LC2218](https://leetcode.com/problems/maximum-value-of-k-coins-from-piles/)
