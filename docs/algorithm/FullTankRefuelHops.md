---
title: 指定距離以内の歩道を一遷移とするグラフ最短遷移数
documentation_of: ../../daily/algorithm/FullTankRefuelHops.hpp
---

## 問題

容量つき満タンから始めるとき、各都市で一回の給油で満タンにしてよい。全頂点対の最少給油回数。

## API

`full_tank_refuels(n,roads,capacity)` は全点対の表。`TankRoad{u,v,liters}` は無向、容量・消費は `uint32_t`。開始時は無料で満タン。同一点は 0、到達不能は `-1`。

## 計算量

時間 $O(N^3+M)$、空間 $O(N^2)$。

## なぜ正しいか

まず最少消費燃料を全点対で計算し、容量以下で通れる都市対に無給油の一走行を表す辺を置く。この新しいグラフで $k>0$ 辺の経路を走るには途中でちょうど $k-1$ 回の給油が必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FullTankRefuelHops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TankRoad>e{{0,1,3},{1,2,4}};auto r=full_tank_refuels(3,e,5);
    assert(r[0][2]==1 && r[0][1]==0);
}
~~~
{% endraw %}
