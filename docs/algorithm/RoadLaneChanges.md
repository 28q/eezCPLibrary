---
title: 障害位置付き多状態の前進費用0・状態変更費用1の最短路
documentation_of: ../../daily/algorithm/RoadLaneChanges.hpp
---

## 問題

同方向に続く車線ごとの障害物と開始車線に対し、前進は無料、同じ地点内で開いている任意車線への横移動は1として最少横移動数を求める。

## API

`road_lane_changes(blocked,lanes,start_lane)` は最少回数、不能なら `nullopt`を返す。

各地点の障害物はビットマスク。車線数は1から30。終点ではいずれの車線でもよい。

## 計算量

N は地点数、L は車線数。 時間 $O(NL)$、領域 $O(L)$。

## なぜ正しいか

前地点から同じ車線に進める状態だけをまず残す。1地点で横移動を2回以上する必要はなく、最良車線から他の全開放車線へ1回で移れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadLaneChanges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=road_lane_changes(std::vector<int>{0,2,0},3,1); assert(a && *a==1);
}
~~~
{% endraw %}
