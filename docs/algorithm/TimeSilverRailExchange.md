---
title: 銀貨と時間を使う列車と両替所の最早到着
documentation_of: ../../daily/algorithm/TimeSilverRailExchange.hpp
---

## 問題

列車ごとに銀貨・時間が必要で各都市に固定枚数の両替操作があるとき、初期資金から各都市までの最少所要時間。

## API

`silver_rail_times(n,roads,exchange,s,initial,state_limit)`。`SilverRail{u,v,coins,time}`、`SilverBooth{coins,time}` の料金・時間は `uint32_t`。到達不能は `nullopt`（各都市）。総状態数が指定上限（既定 5,000,000）を超えれば `length_error`。

## 計算量

$S=(N-1)\max_e a_e$ として時間 $O((N+M)(S+1)\log(N(S+1)))$、空間はヒープを含め $O((N+M)(S+1))$。

## なぜ正しいか

銀貨が $S$ 枚以上あれば、どの目的地にも、これ以降の両替を必要とせず最短時間の単純道を辿れる。したがって余剰を切り捨てられる。都市・所持枚数の組を頂点とし、両替と乗車を非負時間の辺として最短時間を計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TimeSilverRailExchange.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<SilverRail>e{{0,1,3,2}};std::vector<SilverBooth>x{{2,4},{0,0}};
    auto t=silver_rail_times(2,e,x,0,1);assert(t[1]==6);
}
~~~
{% endraw %}
