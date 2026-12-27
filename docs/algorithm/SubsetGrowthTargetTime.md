---
title: 選んだ個数ずつ増える初期和が目標と一致する最速時刻を求める
documentation_of: ../../daily/algorithm/SubsetGrowthTargetTime.hpp
---

非負の資源列から非空部分集合を選び、その和を初期量とする。毎時、選んだ個数だけ増えるとき、量が指定目標にちょうど一致する最少整数時刻を求める。

## API

`eez::daily::subset_growth_target_time(a,target)`

time、初期量 start、増加率 rate。不可能なら nullopt。 目標が全初期資源の総和以上である場合に限る。$N\le200$。

**計算量：** $O(N^4)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsetGrowthTargetTime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subset_growth_target_time({2,3},9); assert(q && q->time==2 && q->rate==2);
}
~~~

## 成立する理由

最終選択数 k を固定し、途中の選択数と k での剰余ごとに最大初期和を保存する。どの和も目標を超えないため、適合する剰余で最大の和がその k の到達時刻を最小化する。

**関連問題：** [ABC192F](https://atcoder.jp/contests/abc192/tasks/abc192_f)
