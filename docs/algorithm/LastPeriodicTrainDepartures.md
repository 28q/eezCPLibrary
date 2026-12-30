---
title: 周期的時刻付き辺で終点への到着期限を満たす最遅出発時刻
documentation_of: ../../daily/algorithm/LastPeriodicTrainDepartures.hpp
---

## 問題

起点・周期・本数で表される有向列車便を乗り継ぎ、期限までに目的地に達する各駅の最も遅い出発時刻を求める。

## API

`last_periodic_train_departures(n, schedules, target, deadline=UINT64_MAX)`。`RepeatingTrain{from,to,first,period,count,ride}` は符号なし 32 bit の時刻係数。周期 0 は同じ時刻に重なる便、本数 0 は運休。乗継時間は 0。

## 計算量

$N$ 駅、$M$ 種の便に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。運行本数を展開しない。

## なぜ正しいか

次の駅に時刻 $D$ までに着けばよいとき、到着が $D$ 以下の最後の運行番号は等差列の切り下げで求まる。逆向きに最も遅い時刻から確定する。各接続を一駅さかのぼると時刻は増えず、遅い締切なら早い締切で使えた便も選べるので、未確定の駅から改善されることはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastPeriodicTrainDepartures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=last_periodic_train_departures(3,{{0,1,2,3,4,1},{1,2,9,0,1,2}},2,14);
    assert(t[0]==8 && t[1]==9);
}
~~~
{% endraw %}
