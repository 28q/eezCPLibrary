---
title: 目標報酬を達成できる最長の再使用待ち日数を求める
documentation_of: ../../daily/algorithm/RewardQuestCooldown.hpp
---

各仕事には一定の非負報酬があり、1 日に 1 件まで実行できる。同じ仕事は実行の間に少なくとも $k$ 日の別日を挟まなければならない。 期限 $D$ 日で目標に届く最大の $k$、不可能、または制限なしを判定する。

## API

`longest_reward_cooldown(rewards,days,target)` は `QuestCooldown::Kind::{impossible,finite,unlimited}` と有限時の `days`。1 日休んでもよい。日数と各報酬は32ビット、目標は64ビット。

~~~cpp
#include "daily/algorithm/RewardQuestCooldown.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{4,3}; auto k=longest_reward_cooldown(a,4,12); assert(k.kind==QuestCooldown::Kind::finite && k.days==1);
}
~~~

## 正当性と計算量

長さ $k+1$ の各ブロックでは同じ仕事を二度使えない。従ってフルブロックは上位 $\min(N,k+1)$ 個の和、余りもその長さまでの上位和が上限。各ブロックに同じ上位順を繰り返せば境界でも間隔を守り、同時達成できる。$k$ が大きいほど可能収入は増えない。再使用なしでも足りれば上限なし、毎日最善でも届かなければ不可能。

時間 $O(N\log N+\log(D+2))$、空間 $O(N)$。
