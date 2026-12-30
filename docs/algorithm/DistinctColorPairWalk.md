---
title: 有向グラフ上の二点同時移動と到着ラベル不一致制約の最短路
documentation_of: ../../daily/algorithm/DistinctColorPairWalk.hpp
---

## 問題


有向グラフ、各頂点の色、区別される2駒の初期・目標位置が与えられる。各回で両方が1辺ずつ進み、到着色が相異なる条件で目標に着く最少回数を求める。 最短の位置対列、または不可能。

## API

`distinct_color_pair_walk(colors,arcs,start,goal,max_states=4000000)` は最少ラウンドの位置対の列、または不可能を返す。

暗黙の待機は許さない（自己辺は可）。異色条件は移動後に課すため、初期状態が目標なら0手。無向辺は両方向を入力する。N² が上限を超えると length_error。

## 計算量

$N$ は頂点数、$M$ は有向辺数。 時間 $O(N^2+M^2)$、領域 $O(N^2+M)$。

## なぜ正しいか

2駒の位置の順序対を状態とし、各駒が実際に取れる1歩を組み合わせたうち異色のものだけを辺にする。全遷移が1回の同期移動なので幅優先探索の距離が最少回数。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctColorPairWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> c{0,1}; std::vector<std::pair<int,int>> e{ {0,1},{1,0}};
    auto s=distinct_color_pair_walk(c,e,{0,1},{1,0}); assert(s && s->size()==2);
}
~~~
{% endraw %}
