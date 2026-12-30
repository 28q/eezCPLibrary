---
title: 木の各頂点に区間内値を割り当てる隣接絶対差和の最大化
documentation_of: ../../daily/algorithm/IntervalStationLevelDifferences.hpp
---

## 問題

木の各駅で許容整数区間から値を選び、隣接駅の値の絶対差の総和を最大化する。最大値と割当を求める。

## API

`interval_station_level_differences(parent, bounds)`。頂点ごとに `pair<int32_t,int32_t>` の閉区間を渡し、`{score,level}` を返す。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

他駅の値を全て固定すると一駅の寄与は絶対値の和で凸。各座標を順次いずれかの端点に寄せても総和は下がらない。親子で選んだ端点の二状態木 DP と復元で最適割当を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalStationLevelDifferences.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto plan=interval_station_level_differences({-1,0,0},{{0,2},{0,0},{3,3}});
    assert(plan.score==3 && plan.level.size()==3);
}
~~~
{% endraw %}
