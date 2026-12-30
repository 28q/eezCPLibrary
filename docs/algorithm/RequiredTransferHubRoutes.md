---
title: 指定頂点集合の少なくとも一頂点を経由する最短距離クエリ
documentation_of: ../../daily/algorithm/RequiredTransferHubRoutes.hpp
---

## 問題

非負運賃の有向網と乗換都市集合がある。各旅程で少なくとも一つ乗換都市を経由する最少費用。

## API

`RequiredTransferHubRoutes(n,roads,hubs)` に `HubFareArc{from,to,cost}` の非負有向運賃を渡す。`fare(s,t)` は乗換点集合を必ず訪れる最小費用を返し、空集合・到達不能は `nullopt`。始点または終点が拠点でもよい。

## 計算量

拠点数 $H$ に対して前処理時間 $O(H(N+M)\log(N+M)+H\log H+N+M)$、格納空間 $O(HN+N+M)$、照会 $O(H)$。

## なぜ正しいか

任意の許される旅程を途中の一拠点で二分すると、それぞれの最短距離の和以上になる。逆に有限な二距離はその拠点で連結できる。各拠点から元グラフ・逆グラフで一度ずつ最短路を求めておけば、照会ごとにその和の最小だけを比較すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RequiredTransferHubRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<HubFareArc>e{{0,2,1},{0,1,3},{1,2,4}};std::vector<int>h{1};
    RequiredTransferHubRoutes r(3,e,h);assert(r.fare(0,2)==7 && !r.fare(2,0));
}
~~~
{% endraw %}
