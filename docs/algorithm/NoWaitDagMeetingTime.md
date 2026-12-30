---
title: 二つの重み体系の DAG で同じ総重みとなる最小経路長
documentation_of: ../../daily/algorithm/NoWaitDagMeetingTime.hpp
---

## 問題

前向きの経路網の各辺に二人分の所要時間が与えられる。二人が同じ駅を同時に出発し、途中で待たず経路を別々に選び、同じ終点に同時に着ける最早時刻を求める。

## API

`earliest(n, roads, s, t, horizon)`。`Road{from,to,time_a,time_b}` は番号増加方向、所要時間は非負整数。指定時刻上限の範囲内で厳密。上限外は探索しない。

## 計算量

上限を $H$ として時間 $O((N+M)(H+1))$、空間 $O(N(H+1)+M)$。上限 0 でも 0 時刻の遷移を扱う。

## なぜ正しいか

各人について駅番号順に、到達時刻にその辺の所要時間を足して次の駅へ伝える。待てないので、それ以前の時刻を埋めない。二人の経路は独立に選べるため、終点の二つの真偽表に共通する最初の時刻が答え。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoWaitDagMeetingTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=NoWaitDagMeetingTime;std::vector<P::Road> e{{0,2,1,2},{0,1,1,2},{1,2,1,2}};
    assert(P::earliest(3,e,0,2,10)==2);
}
~~~
{% endraw %}
