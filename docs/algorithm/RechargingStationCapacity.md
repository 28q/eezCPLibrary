---
title: 補給地点の間を何度でも満充電しながら移動する最小電池容量
documentation_of: ../../daily/algorithm/RechargingStationCapacity.hpp
---

## 問題

道路距離と補給駅集合から、指定した各補給駅対の間を移動できる最小タンク容量を問い合わせる。

## API

`recharging_station_capacity(n, roads, stations, missions)`。`RechargeRoad{a,b,length}` の長さは非負。駅は都市番号、重複なし。各照会の両端は指定駅で、同じ駅の答えは 0。駅のない成分を含んでもよい。

## 計算量

駅数 $K$、照会数 $Q$ で時間 $O((N+M)\log(N+M)+(K+Q)\alpha(K))$、空間 $O(N+M+K+Q)$。

## なぜ正しいか

全駅から同時に Dijkstra を行い、各頂点に最寄り駅を割り当てる。所有駅の違う道路 $(u,v)$ は、その二駅を $d_u+w+d_v$ 以下の容量で直接つなげる。逆に容量 $C$ で駅間を一充電で結ぶ経路上のどの境界でも、両端の最寄り駅までの距離を使えば境界料金は $C$ 以下。従って閾値ごとの駅の連結はこの境界グラフだけで完全に表現できる。費用順の併合木を作り、二駅の LCA の値を答える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RechargingStationCapacity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=recharging_station_capacity(4,{{0,1,4},{1,2,2},{2,3,4}},{0,2,3},{{0,3},{2,3}});
    assert(r[0]==6 && r[1]==4);
}
~~~
{% endraw %}
