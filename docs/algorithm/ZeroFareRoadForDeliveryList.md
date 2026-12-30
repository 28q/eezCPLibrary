---
title: 一辺重みを0にすることで全指定頂点対距離和を最小化
documentation_of: ../../daily/algorithm/ZeroFareRoadForDeliveryList.hpp
---

## 問題

非負距離の無向道路網と配達の始終点リストに対し、最大一本道路を無料にした後の配達最短距離の総和を最小化する。

## API

`zero_fare_road_for_delivery_list(n,edges,trips)`。`FreeRoadCandidate` の長さは非負 32 bit、配達リストは重複可。配達距離の最適総和が `uint64_t` を超えれば `overflow_error`。

## 計算量

配達数 $Q$ に対し時間 $O(N(N+M)\log(N+M)+MQ)$、空間 $O(N^2+M)$。

## なぜ正しいか

各駅からの最短距離を先に計算する。無料化した辺を通る回数は高々一度で十分であり、配送ごとに通らない・どちらかの向きに通る三通りの距離を比べる。全配達について同じ辺を使ってコストを合計し、全候補の最小を選ぶ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ZeroFareRoadForDeliveryList.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto ans=zero_fare_road_for_delivery_list(3,{{0,1,8},{1,2,3}},{{0,2},{0,1}});
    assert(ans && ans->first==3 && ans->second==0);
}
~~~
{% endraw %}
