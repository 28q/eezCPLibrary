---
title: 頂点値非減少経路の異なる値の個数最大化
documentation_of: ../../daily/algorithm/MonotoneLevelRoadScore.hpp
---

## 問題

無向道路の各駅に高さがある。出発地から目的地まで高さを一度も下げずに進める旅程で、訪れる異なる高さの数を最大化する。

## API

`monotone_level_road_score(level,edges,start,goal)`。`level` は符号付き 64 bit 高さ列、`edges` は無向駅対。始点と終点が同じなら 1。

## 計算量

時間 $O(N\log N+(N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

同じ高さの辺で結ばれた塊の中は自由に往来できる。各塊を一点に縮め、高い方への辺だけを残すと DAG になる。訪れる高さが変わるごとに得点が 1 増えるので、塊の高さ順の最大値 DP で求まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneLevelRoadScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(monotone_level_road_score({1,2,2,5},{{0,1},{2,3},{1,2}},0,3)==3);
}
~~~
{% endraw %}
