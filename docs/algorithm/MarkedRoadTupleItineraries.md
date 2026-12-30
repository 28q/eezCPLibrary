---
title: 指定辺を少なくとも一度通る K 頂点の列の個数
documentation_of: ../../daily/algorithm/MarkedRoadTupleItineraries.hpp
---

## 問題

辺に印のある木と整数 K に対し、K 個の訪問地点を順に最短路で結んだとき印付き辺を通る地点列を数える。

## API

`marked_road_tuple_itineraries(parent, marked, k, mod)`。根に対応する `marked` は 0、他は親辺の印 (0/1)。`mod>0`。長さ 0, 1 の答えは 0。

## 計算量

時間 $O(N+C\log K)$、空間 $O(N)$（$C$ は印なし連結成分数、$K\ge2$）。

## なぜ正しいか

印付き辺を使わないことと、全訪問地点が同じ印なし連結成分に属することは同値。長さ正の列について全列から各成分内に閉じる列を引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MarkedRoadTupleItineraries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(marked_road_tuple_itineraries({-1,0,1},{0,1,0},2,100)==4);
}
~~~
{% endraw %}
