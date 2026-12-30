---
title: 辺の0/1状態を最少変更して一つの最短路の辺だけを1にする
documentation_of: ../../daily/algorithm/RepairOnlyOneShortestRoute.hpp
---

## 問題

無向辺の初期開閉状態に対し、元のグラフの最少辺数の道一本だけを開け残りを閉じる。必要な状態変更が最少の操作列。

## API

`repair_only_one_shortest_route(n, roads, s, t)`。`RepairableRouteEdge{a,b,open}` の `open` は真偽。`RouteRepairPlan{route,edits}` の `route` は順序付き辺 ID、`edits` は `(辺 ID,変更後の状態)`。到達不能は `nullopt`。

## 計算量

$N$ 都市・$M$ 道路で時間・空間 $O(N+M)$。

## なぜ正しいか

辺数最短路の長さ $L$ はどれを選んでも同じ。初めに開いている辺の数を $B$、選択経路内で開いている辺の数を $A$ とすると、開ける変更と閉める変更は合計 $L+B-2A$ 回。BFS の距離が一段増える辺だけの DAG で $A$ を最大化し、その経路上だけを開通状態に合わせればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepairOnlyOneShortestRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=repair_only_one_shortest_route(3,{{0,1,true},{1,2,false},{0,2,false}},0,2);
    assert(p && p->route==std::vector<int>({2}) && p->edits.size()==2);
}
~~~
{% endraw %}
