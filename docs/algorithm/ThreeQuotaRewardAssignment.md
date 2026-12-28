---
title: 三つの所属枠をちょうど満たし、個人別の報酬合計を最大化する
documentation_of: ../../daily/algorithm/ThreeQuotaRewardAssignment.hpp
---

各人には三種類の所属に応じて別々の報酬がある。一人を一所属に割り当て、三つの定員を過不足なく満たす。 達成可能な最大報酬を返す。

## API

`three_quota_reward_assignment(rewards,x,y)`。各組は三つの符号付き32ビット報酬、第三枠の人数は残り。$N\le10^6$。

~~~cpp
#include "daily/algorithm/ThreeQuotaRewardAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::int32_t,3>> a{ {5,2,1},{9,8,3},{1,2,7} };assert(three_quota_reward_assignment(a,1,1)==20);
}
~~~

## 正当性と計算量

第一・第二の差が大きい順に並べる。先の人を第二、後の人を第一にしているなら交換して損しない。境界ごとに、第三を基準とした増分の上位 $X$ 個と後方の上位 $Y$ 個をヒープで集計する。

時間 $O(N\log N)$、空間 $O(N)$。
