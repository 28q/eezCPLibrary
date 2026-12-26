---
title: 半分の重量が出口に着くまでに起きる行き違いを数える
documentation_of: ../../daily/algorithm/WeightedBarnExitMeetings.hpp
---

## 問題

線上の等速移動で出会った二人は向きを交換する。両端に到着した人の重みが全体の半分以上になる時刻とその時点までの出会い数。

## API

`weighted_barn_exit_meetings(length, cows)`。`BarnWalker{position, weight, direction}` は正の重さと向き $-1,+1$ を持つ。位置は異なり両端の内側。戻り値 `.time`, `.meetings`。空列は両方 0。

## 計算量

$N$ 人に対して時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

衝突で速度を交換する二人は軌跡だけ見ればすれ違う。端への到達時刻はこの直進する軌跡から求まるが、実際の人は順序を保つため、左へ退出するイベントには残った人の左端、右退出には右端の重さを割り当てる。得た時刻 $T$ までに交差する軌跡は、右向きが左向きの左側にいて位置差が $2T$ 以下の組にちょうど一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedBarnExitMeetings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=weighted_barn_exit_meetings(10,{{2,3,1},{8,3,-1}});
    assert(r.time==8 && r.meetings==1);
}
~~~
{% endraw %}
