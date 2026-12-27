---
title: 全ての指定旅程を同時に実現する道路の一方通行化
documentation_of: ../../daily/algorithm/SimultaneousDirectedTripDemands.hpp
---

## 問題

無向道路網の全道路に一つずつ向きを付ける。指定された出発駅から到着駅への経路が全て同時に存在する向き付けを求める。

## API

`SimultaneousDirectedTripDemands::solve(n, roads, trips)` は `optional<vector<pair<int,int>>>`。駅 0 始まり、道路と旅程はいずれも端点対。多重辺・非連結可。

## 計算量

要求数を $Q$ として時間 $O((N+M+Q)\alpha(N))$、空間 $O(N+M+Q)$。

## なぜ正しいか

橋を除いた各成分は DFS の木辺を下向き、戻り辺を上向きにすれば強連結になる。橋の森で各旅程の始点から LCA までは上向き、LCA から終点までは下向きが必須。頂点差分を子から親へ集め、橋の両方向が要求されていないことが必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousDirectedTripDemands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}}, q{{0,2},{2,0}};
    assert(!SimultaneousDirectedTripDemands::solve(3,e,q));
}
~~~
{% endraw %}
