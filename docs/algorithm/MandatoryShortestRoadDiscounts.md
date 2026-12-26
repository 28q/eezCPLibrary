---
title: 必須の最短路辺と費用を下げれば必須にできる辺を分類する
documentation_of: ../../daily/algorithm/MandatoryShortestRoadDiscounts.hpp
---

## 問題

正の有向道路グラフで各辺を、全最短旅程が必ず通る、その辺だけ値下げすれば必須にできる、どちらでもない、に分ける。

## API

`mandatory_shortest_road_discounts(n, roads, s, t)`。`MandatoryRoad{from,to,weight}` は正の `uint32_t`、値下げ後も 1 以上。各辺に `MandatoryRoadClass{required,discount}` を返す。`discount` は新たに必須にできる時だけ値を持つ。到達不能なら全辺が不可。乱数・経路数の剰余比較を使わない。

## 計算量

$N$ 頂点、$M$ 辺で時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

始点距離 $d$ と終点までの距離 $h$ を求め、$d_u+w+h_v=D$ の辺だけを残す。各最短路は始点距離の各中間レベルをちょうど一度横切る。辺 $u\to v$ は区間 $(d_u,d_v)$ を横切る。他の最短路用の辺も $d_u$ のすぐ右を横切れば、その辺を使う最短路はこの辺を使えない。従ってそのレベルの被覆数が 1 かどうかで必須性が厳密に分かる。必須でない辺を必須にするには、最短距離 $D$ より真に短くする最小の値下げ $d_u+w+h_v-D+1$ が正の重みを残せばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MandatoryShortestRoadDiscounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=mandatory_shortest_road_discounts(3,{{0,1,2},{1,2,2},{0,2,6}},0,2);
    assert(a[0].required && a[2].discount==3);
}
~~~
{% endraw %}
