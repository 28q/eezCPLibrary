---
title: 二始点から同一終点に達する最小重み有向部分グラフ
documentation_of: ../../daily/algorithm/SharedTwoOriginRoadSubgraph.hpp
---

## 問題

正の費用を持つ有向路から、二つの始点が同一の目的地に達するために購入すべき道路集合の最小費用を求める。

## API

`shared_two_origin_road_subgraph(n, roads, source_a, source_b, target)`。`PurchasedRouteArc{from,to,cost}` は有向、費用は非負の `uint32_t`。結果は `(費用, 合流駅)`。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最適な二経路は、一度合流した後に同じ経路を辿る形に直せる。最初の合流駅を固定すれば、二始点からそこへの最短費用と、そこから目的地への最短費用の和が候補。これら三経路が他にも辺を共有すればその購入費はさらに安くなり、最適形の下界と合わせて最小候補が正答となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedTwoOriginRoadSubgraph.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=shared_two_origin_road_subgraph(4,{{0,2,3},{1,2,2},{2,3,4}},0,1,3);
    assert(z && z->first==9 && z->second==2);
}
~~~
{% endraw %}
