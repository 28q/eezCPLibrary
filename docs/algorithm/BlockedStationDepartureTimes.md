---
title: 各駅で発車を禁じる離散時刻を避けて最早到着する
documentation_of: ../../daily/algorithm/BlockedStationDepartureTimes.hpp
---

## 問題

都市ごとの有限個の発車禁止時刻と移動時間つき道路に対し、待機を許すときの最早到着時刻を求める。

## API

`blocked_station_departure_times(banned, roads, src, dest, begin=0)`。各駅の発禁時刻は任意順の `uint32_t` 列。道路は `BlockedDepartureRoad{a,b,minutes}`。終点到達時に待つ必要はない。0 時間道路も許す。

## 計算量

禁止時刻の総数 $B$、道路数 $M$、都市数 $N$ に対して時間 $O(B\log(B+2)+(N+M)\log(N+M+2)+N\log(B+2))$、空間 $O(N+M+B)$。

## なぜ正しいか

駅の連続する禁止時刻を閉区間にまとめる。到着が禁止区間の中ならその右端の次、そうでなければ今が最初の発車可能時刻。この関数は非減少で、早く着いた旅客は遅く着いた旅客の出発を再現できる。従って最早到着を確定する Dijkstra 法の各頂点で一回だけ区間を二分探索すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BlockedStationDepartureTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(blocked_station_departure_times({{0,1},{4},{}},{{0,1,2},{1,2,1}},0,2)==6);
}
~~~
{% endraw %}
