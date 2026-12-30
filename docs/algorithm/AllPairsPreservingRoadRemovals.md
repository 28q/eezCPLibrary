---
title: 全頂点対最短距離を保存する最大辺削除
documentation_of: ../../daily/algorithm/AllPairsPreservingRoadRemovals.hpp
---

## 問題

正の辺長を持つ無向道路網で、全ての駅対の距離を変えずに一斉撤去できる最大本数と道路番号を求める。

## API

`all_pairs_preserving_road_removals(n, roads)`。`DistancePreservingRoad{u,v,length}` は長さ正の無向道路。平行辺・ループ可。

## 計算量

時間 $O(N^3+M)$、空間 $O(N^2+M)$。

## なぜ正しいか

真の距離より長い辺は不要。距離そのものの辺でも、別駅を経由して同距離になるなら、正辺長なので二つのより短い距離に分解できる。距離の昇順で帰納すれば、そのような辺を一斉に消してよい。分解できない二駅間ではその距離の直接辺を少なくとも一本残す必要があり、平行辺の代表一本だけを残す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AllPairsPreservingRoadRemovals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((all_pairs_preserving_road_removals(3,{{0,1,2},{1,2,3},{0,2,5}})==std::vector<int>{2}));
}
~~~
{% endraw %}
