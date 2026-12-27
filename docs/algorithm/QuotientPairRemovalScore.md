---
title: ちょうど指定組を除算ペアにして、商と残った値の総和を最小化する
documentation_of: ../../daily/algorithm/QuotientPairRemovalScore.hpp
---

正整数の袋から相異なる二要素をちょうど $K$ 回ずつ取り除き、各組で向きを選んで整数商を支払う。残った要素は値をそのまま支払う。 最小総額と分子・分母になる元添字の組を返す。

## API

`quotient_pair_removal_score(values,k)`。各値は32ビット正、件数100万以下、$2K\le N$。

~~~cpp
#include "daily/algorithm/QuotientPairRemovalScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,3,7}; assert(quotient_pair_removal_score(a,2).score==0);
}
~~~

## 正当性と計算量

小さい方を分子にすると異値の組は0、等値の組は1。組に使った値より大きい値が余っていれば交換しても、商の増加は高々1で余りの節約がそれ以上。従って最大の $2K$ 個を使える。昇順に前後半を同じ順位で組ませれば、同値が $K$ 回を超える値についてだけ避けられない個数の等値組ができる。

時間 $O(N\log N)$、空間 $O(N)$。
