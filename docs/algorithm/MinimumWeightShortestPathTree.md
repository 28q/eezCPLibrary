---
title: 全都市への最短距離を保存する木の建設費を最小にする
documentation_of: ../../daily/algorithm/MinimumWeightShortestPathTree.hpp
---

## 問題

路線費用が移動距離でも建設費でもある正重み無向網から、首都への全距離を保存した最安の辺部分集合を選ぶ。

## API

`minimum_weight_shortest_path_tree(n, roads, capital)`。`RouteTreeRoad{a,b,length}` は **正** の `uint32_t` 長。戻り値は `{weight, parent_edge}`、首都の辺は −1。同じ条件なら小さい辺 ID 優先。非連結なら `nullopt`。

## 計算量

$N$ 都市・$M$ 道路で時間 $O(N+M\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最短路木で各非根頂点 $v$ の最後に使えるのは $d_u+w=d_v$ の辺だけ。正の辺長により、この条件を満たす辺を一つずつ選ぶだけで親へ進むたび距離が厳密に減り、必ず根へ届く。従って全体の和を最小化するには、各頂点の候補の最小重みを独立に選べばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumWeightShortestPathTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=minimum_weight_shortest_path_tree(3,{{0,1,3},{0,2,5},{1,2,2}},0);
    assert(r && r->weight==5 && r->parent_edge[2]==2);
}
~~~
{% endraw %}
