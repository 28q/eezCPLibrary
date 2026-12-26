---
title: 指定駅の転換器で通れる線路の種類を替える
documentation_of: ../../daily/algorithm/StationTrackModeSwitches.hpp
---

## 問題

二種類の線路がある無向網で、転換駅にいるときだけ利用できる線路種を無料で反転する。出発モードからの最少乗車区間数。

## API

`track_mode_rides(n,rails,switches,s,mode)` は全駅への乗車数。`SwitchRail{u,v,mode}` は無向、`mode` は 0/1。転換操作は乗車数に含まれない。到達不能は -1。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

各都市を 2 モードに複製し、同一モード上の線路を費用 1、指定駅でのモード転換を費用 0 の辺として追加する。0–1 BFS の距離は乗車数になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationTrackModeSwitches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<SwitchRail>e{{0,1,0},{1,2,1}};std::vector<int>v{1};
    assert(track_mode_rides(3,e,v,0,0)[2]==2);
}
~~~
{% endraw %}
