---
title: 頂点の接続道路の色を一斉反転し全辺同色にする最少操作
documentation_of: ../../daily/algorithm/IncidentRoadColorToggles.hpp
---

## 問題

二色の無向辺に対し、頂点一つに接続する辺全部を一斉反転できる。全辺が同色となる最少の頂点反転集合を求める。

## API

`incident_road_color_toggles(n, roads)`。`ColoredToggleRoad{a,b,color}` は自己ループなし、色は 0/1。各操作は頂点に接続する全辺の色を反転。`{color,vertices}` を返し、同じ手数なら最終色 0 を優先。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

同じ頂点を二回反転しても打ち消すので、各頂点の操作回数は 0 または 1 だけでよい。目標色 $t$ を決めると、辺ごとに両端の操作ビットの XOR が「辺の色 XOR $t$」になる。連結成分内の一頂点を 0 に固定して二通りのビットを伝播し、矛盾があればその目標は不可能。成分全体を反転したもう一つの解と比べ、少ない方だけを採れば最小になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncidentRoadColorToggles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=incident_road_color_toggles(3,{{0,1,0},{1,2,1}});
    assert(r && r->vertices.size()==1);
}
~~~
{% endraw %}
