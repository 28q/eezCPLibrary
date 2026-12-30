---
title: 始点距離非増加の辺を高々一度通る最小到達距離層
documentation_of: ../../daily/algorithm/SingleRetreatCapitalLayers.hpp
---

## 問題

有向道路網と全駅に到達できる首都に対し、首都からの距離が増えない辺を高々一度使って各駅から到達できる最小距離層を求める。

## API

`single_retreat_capital_layers(n, arcs, capital)`。駅は $[0,N)$、全駅が首都から到達可能。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

BFS 距離が増加する辺だけなら層順の DAG。距離が増えない辺を使った後でさらに進んでも、直後の駅より小さい層にはならない。したがって増加辺は次駅の最良値、非増加辺は次駅の距離そのものを候補にし、層の降順に計算すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRetreatCapitalLayers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=single_retreat_capital_layers(3,{{0,1},{1,2},{2,0}},0);
    assert((d==std::vector<int>{0,0,0}));
}
~~~
{% endraw %}
