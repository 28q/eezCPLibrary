---
title: 辺ごとの分割点数が大きいグラフの歩数制限内到達頂点数
documentation_of: ../../daily/algorithm/SubdividedRoadBudget.hpp
---

## 問題

各無向辺の途中に指定個数の停留所を挿入。一定歩数で到達できる元駅と中間駅の総数。

## API

`subdivided_road_budget(n,roads,s,budget)` の各 `SubdividedRoad{u,v,stops}` は、元の2駅の間に `stops` 個の新駅が直列に入ることを表す。道路ごとの新駅は別々。多重辺可。戻り値は非負64ビットの到達地点数。

## 計算量

$O(N+M\log M)$ 時間、$O(N+M)$ 領域。挿入駅数や歩数の大きさには依存しない。

## なぜ正しいか

元の都市だけからなるグラフで1本の重みを挿入駅数+1にすると元駅への距離は変わらない。各辺内部は両端の残り歩数でそれぞれ到達する接頭部・接尾部の和集合なので、その駅数と到達長合計の小さい方だけを足せばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubdividedRoadBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<SubdividedRoad> e{{0,1,10},{0,2,1},{1,2,2}};
    assert(subdivided_road_budget(3,e,0,6)==13);
}
~~~
{% endraw %}
