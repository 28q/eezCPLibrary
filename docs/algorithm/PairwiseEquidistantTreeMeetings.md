---
title: 木で任意二頂点が同距離となる K 頂点集合の個数
documentation_of: ../../daily/algorithm/PairwiseEquidistantTreeMeetings.hpp
---

## 問題

木と K に対し、異なる K 駅からなる集合で、どの二駅間の距離も等しいものを数える。

## API

`pairwise_equidistant_tree_meetings(parent, k, mod)`。`k` 非負、法は正の `uint32_t`。空集合は 1 通り。

## 計算量

$K\ge3$ では時間 $O(N^2K)$、補助空間 $O(N+K)$。

## なぜ正しいか

三駅以上が互いに等距離なら、それらの三経路の分岐点から全駅は等距離で、各駅は異なる枝にある。逆に、中心・半径を固定して異なる $K$ 本の枝から 1 駅ずつ選べば条件を満たす。枝ごとの個数の基本対称式を DP で足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PairwiseEquidistantTreeMeetings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(pairwise_equidistant_tree_meetings({-1,0,0,0,0},3,1000)==4);
}
~~~
{% endraw %}
