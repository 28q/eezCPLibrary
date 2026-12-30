---
title: セルの通過可否開始時刻付き格子の待機不可最短路
documentation_of: ../../daily/algorithm/ForcedOpeningTimesWalk.hpp
---

各セルに初めて進入可能な時刻がある盤面で、左上から毎秒必ず四近傍の一つへ移る。元のセルで待機できないとき、右下へ着く最少時刻を求める。

## API

`forced_opening_times_walk(a)`。解禁時刻は非負、左上は0。1セル盤は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ForcedOpeningTimesWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(forced_opening_times_walk({{0,1,10}})==10);
    assert(!forced_opening_times_walk({{0,2}}));
}
~~~
{% endraw %}

## 正当性

最初の一歩が可能なら、入ってきた辺を往復して2秒ずつ待てる。格子は二部グラフなので特定セルへの到着時刻の偶奇は固定される。各辺で解禁時刻以上かつ正しい偶奇の最小時刻に緩和すればよい。

## 計算量・制約

$N=HW$ として時間 $O(N\log N)$、領域 $O(N)$。時刻は64ビット。
