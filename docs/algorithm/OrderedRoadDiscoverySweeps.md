---
title: 順序固定の辺緩和を反復して全木頂点を発見する最少走査回数
documentation_of: ../../daily/algorithm/OrderedRoadDiscoverySweeps.hpp
---

## 問題

木の道路を固定順に繰り返し走査し、既知の町につながる道路を見たら新しい町を描く。全て描く最小周回数を求める。

## API

`ordered_road_discovery_sweeps(n, roads, start)` は始点以外の発見に要する周回数を返す。駅が 1 個なら 0。`roads` の配列順が走査順。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

木で次駅を最初に描けるのは始点からの一意の道を通ったときだけ。直前の辺より走査順が後なら同じ周、そうでなければ次周に進む。最も遅い駅の周番号が答えになる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedRoadDiscoverySweeps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ordered_road_discovery_sweeps(3,{{1,2},{0,1}},0)==2);
}
~~~
{% endraw %}
