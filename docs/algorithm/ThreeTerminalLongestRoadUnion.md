---
title: 木の三頂点を結ぶ最小部分木の辺長最大化
documentation_of: ../../daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
---

## 問題

木から異なる三駅を選ぶ。それらを結ぶ単純路の和集合に含まれる道路本数を最大化し、その三駅を返す。

## API

`three_terminal_longest_road_union(parent)`。駅が 3 未満なら `nullopt`。道路長はすべて 1。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

直径の両端 $a,b$ を固定し、直径路からの距離が最大の第三駅を選ぶ。任意の三駅の骨格は分岐点からの三本の腕である。三腕の分岐点を除く三方向のうち少なくとも一方向には固定した直径が入らない。この腕は、その先端から直径までの距離以下。残る二腕の和は二駅間距離なので直径以下である。三駅が一直線上なら総長は直径以下。直径路と最遠駅の組がこの上界を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeTerminalLongestRoadUnion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=three_terminal_longest_road_union({-1,0,0,0});
    assert(q && q->first==3);
}
~~~
{% endraw %}
