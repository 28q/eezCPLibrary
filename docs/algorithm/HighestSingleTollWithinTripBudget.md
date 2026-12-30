---
title: 総辺重み上限の始点終点間歩道に含められる最大辺重み
documentation_of: ../../daily/algorithm/HighestSingleTollWithinTripBudget.hpp
---

## 問題

有向の有料道路網、出発駅、到着駅、総予算が与えられる。予算内の行程に含められる最も高い一回の道路利用料とその道路を求める。

## API

`HighestSingleTollWithinTripBudget::best(n,arcs,s,t,budget)` に有向道路 `Arc{u,v,cost}` を渡す。`budget` は `uint64_t`。駅・辺の再訪を許す行程で、一回以上使う道路が必要。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

候補辺 $u\to v$ を必ず通る最安費用は、始点から $u$ の最短費用、辺の料金、$v$ から終点の最短費用の和。前向き・逆向きの最短路を一度ずつ使い、候補をすべて判定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HighestSingleTollWithinTripBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=HighestSingleTollWithinTripBudget;
    std::vector<T::Arc> e{{0,1,7},{1,2,3},{0,2,5}};
    auto z=T::best(3,e,0,2,9);
    assert(z && z->cost==5 && z->road==2);
}
~~~
{% endraw %}
