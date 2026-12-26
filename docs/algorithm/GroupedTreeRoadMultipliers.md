---
title: 道路の正乗数を配分して全都市対の距離和を最大化する
documentation_of: ../../daily/algorithm/GroupedTreeRoadMultipliers.hpp
---

## 問題

与えられた乗数を木の各辺へ積として配分する。空群を最少にしてから、すべての都市対の距離和を最大にする。

## API

`grouped_tree_road_multipliers(parent, factors, mod=1000000007)`。$N\ge2$、個々の `uint32_t` 乗数は 2 以上で不可分の品とみなす。各辺の長さは配った値の積、空なら 1。任意の正の 32 bit 法を指定可。

## 計算量

$N$ 都市、$M$ 乗数に対し時間 $O(N\log N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

辺を切った片側の大きさが $s$ なら、この辺を通る頂点対は $s(N-s)$ 組。大きい辺長を大きい寄与に対応させるのが最適。乗数が多すぎるとき、複数個を持つ小さいグループから最大グループへ一個移しても値は減らない。さらに最大グループには大きい乗数から集めるのがよい。まとめた積は巨大なので、数学的に最大であることを保ったまま最後の辺に割り当て、値だけを法で計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GroupedTreeRoadMultipliers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(grouped_tree_road_multipliers({-1,0,1},{2,3,5},1000)==34);
}
~~~
{% endraw %}
