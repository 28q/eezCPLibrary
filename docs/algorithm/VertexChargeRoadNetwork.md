---
title: 辺費用が頂点費用の和の完全グラフ＋追加辺の最小全域木
documentation_of: ../../daily/algorithm/VertexChargeRoadNetwork.hpp
---

## 問題

都市の料金からすべての都市間に料金和で道を造れ、別に特価の道路候補もある。全都市を結ぶ最小建設費と選ぶ道路を求める。

## API

`vertex_charge_road_network(fee, offers)`。`CityRoadOffer{a,b,price}`、各料金は非負 `uint32_t`。`{cost, edges}` を返し、各 `ChosenCityRoad{a,b,offer}` の `offer=-1` は一般の端点料金の和で建設、他は特価の入力 ID。

## 計算量

$N$ 都市・$M$ 特価候補に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最安料金の都市を $h$ とする。一般辺 $(u,v)$ を使う代わりに $u-h-v$ を考えると、両辺の料金はいずれも元の辺以下である。したがって各費用閾値で実現する連結性は、一般辺を $h$ を中心にした星型だけに減らしても変わらない。星型と全特価辺を合わせて Kruskal 法を行えばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/VertexChargeRoadNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=vertex_charge_road_network({3,8,4},{{1,2,1}});
    assert(r.cost==8 && r.edges.size()==2);
}
~~~
{% endraw %}
