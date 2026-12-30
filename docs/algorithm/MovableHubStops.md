---
title: 未定端点を一頂点にまとめて追加したグラフの全候補最短距離
documentation_of: ../../daily/algorithm/MovableHubStops.hpp
---

## 問題

無向交通網と、片方の駅だけが決まっている路線のリストが与えられる。未定端点をすべて同じ候補駅に置いたとき、始点から終点への最少移動回数を全候補駅について求める。

対応する競技問題: [ABC257F](https://atcoder.jp/contests/abc257/tasks/abc257_f)。

## API

`movable_hub_stops(n,edges,loose,s,t)` の `loose` は未定路線の固定端。既存辺も追加辺も無向・長さ1。0始まりの全候補駅について距離を返し、到達不能は −1。多重辺と自己ループ可。

## 計算量

$O(N+M+K)$ 時間・領域。$K$ は未定路線数。

## なぜ正しいか

候補駅 $i$ を通らない経路は元の交通網に含まれる。$i$ を通る単純路では、$i$ までの区間において追加辺は高々最後の1本だけ、$i$ から先でも最初の1本だけ。両側の選択を独立に最小化でき、結合が歩道になっても有効な到達距離上界を与える。2回の BFS で全候補に必要な距離がそろう。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MovableHubStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> roads{{0,1},{3,4}};
    std::vector<int> loose{1,3};
    assert(movable_hub_stops(5,roads,loose,0,4)==std::vector<int>({2,3,4,3,2}));
}
~~~
{% endraw %}
