---
title: 到着時刻の切り上げを省略して締切内に到達する最少省略回数
documentation_of: ../../daily/algorithm/RoadRestSkipBudget.hpp
---

## 問題

順に走る各区間の所要tickと時刻目盛が与えられる。中間到着では原則として次の目盛まで待つ。締切に間に合うために待機を省く最少回数を求める。

## API

`road_rest_skip_budget(travel_ticks,period,deadline_ticks)` は最少の休憩省略回数、または不可能を返す。

period は正。到着時刻が既に目盛ぴったりなら待ちは0。最終到着には待機がない。分速や距離を整数のtickに換算して使え、浮動小数点誤差がない。

## 計算量

N は入力要素数。 時間 $O(N^2)$、領域 $O(N)$。

## なぜ正しいか

先頭からの区間数と省略数を固定した最速到着時刻を持つ。通常の遷移では次の period 倍数へ切り上げ、省略ならそのまま通過する。遅い時刻の状態が有利になることはないので各状態1値で十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadRestSkipBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{1,3,2};assert(road_rest_skip_budget(t,4,8)==1);
}
~~~
{% endraw %}
