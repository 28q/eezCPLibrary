---
title: 駅ごとに到達距離と定額の異なる乗合の最小旅費
documentation_of: ../../daily/algorithm/FlatFareLocalTaxiRelays.hpp
---

## 問題

距離付き道路網で各駅のタクシーを初乗りするたび定額を払い、走行上限まで送ってもらえる。始点から終点への最小総額と乗継駅を求める。

## API

`FlatFareLocalTaxiRelays::solve(taxis, roads, s, t)`。`Taxi{radius,fare}` と `Road{u,v,length}` は非負 32 bit の距離・運賃を持つ。`optional<Result>` は不達なら空、`Result{cost, stops}` は経由した全道路ではなく乗継駅のみ。

## 計算量

$N$ 駅 $M$ 辺に対し、時間 $O(N(N+M)\log(N+M+1))$、空間 $O(N^2+M)$。

## なぜ正しいか

ある駅からの一乗車で到達できる駅は道路距離がそのタクシーの上限以内の駅で、全て同じ運賃である。支払額の最小が確定した駅だけを起点に距離制限付き Dijkstra を行い、その結果を乗継料金の Dijkstra に緩和する。運賃が非負なので同じタクシーを二度利用する必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FlatFareLocalTaxiRelays.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=FlatFareLocalTaxiRelays;
    const std::vector<R::Taxi> t{{3,8},{4,2},{0,0}};
    const std::vector<R::Road> e{{0,1,3},{1,2,4}};
    auto ans=R::solve(t,e,0,2);
    assert(ans && ans->cost==10 && ans->stops.size()==3);
}
~~~
{% endraw %}
