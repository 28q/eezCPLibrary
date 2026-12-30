---
title: 閾値超過タスクの直後に d 日の空白を置く報酬最大化
documentation_of: ../../daily/algorithm/HighRewardRestDays.hpp
---

各仕事は一度だけ選べ、任意の日に一件実行できる。報酬が $M$ を超す仕事の翌日から $d$ 日間は全ての仕事ができない。 与えられた日数内で得られる最大の報酬を求める。

## API

`max_rest_day_rewards(rewards,days,limit,rest)`。全報酬・日数は非負32ビット。使わない仕事や空き日を許す。全仕事数は32ビット以内。

~~~cpp
#include "daily/algorithm/HighRewardRestDays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{9,8,5,5}; assert(max_rest_day_rewards(a,4,5,2)==19);
}
~~~

## 正当性と計算量

大報酬を $h$ 件選ぶなら、それらと間の休みは少なくとも $h+(h-1)d$ 日（$h>0$）。残り日数には小報酬を入れられる。小報酬を先に並べ、後ろに大報酬と必要な休みを交互に置けばこの上界は達成できる。件数ごとの最大収入は各グループの降順累積和で得られる。

仕事数 $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。
