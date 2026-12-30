---
title: 隣接する元の値の大小関係を保つ正整数列の最小総和
documentation_of: ../../daily/algorithm/NeighborRatingRewards.hpp
---

整数列 A に対し、隣接2項の A の値が異なるとき B も同じ厳密な大小関係を満たす正整数列 B を選び、総和を最小化する。

## API

`eez::daily::neighbor_rating_rewards(ratings)`

各点で同時に最小となる配分と、その総和。 同点間には制約なし。空列の総数は零。総和は `int64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborRatingRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=neighbor_rating_rewards({1,0,2}); assert((p.amount==std::vector<int>{2,1,2}) && p.total==5);
}
~~~

## 成立する理由

左からの連続上昇長と右からの連続上昇長は、それぞれ値を一ずつ増やす必要から下界になる。二方向の下界の最大を配ると、すべての辺を満たして点ごとの下界と一致する。

**関連問題：** [LC135](https://leetcode.com/problems/candy/)
