---
title: 木の頂点部分集合の誘導連結成分数の分布
documentation_of: ../../daily/algorithm/InducedTreeRegionCountProfile.hpp
---

## 問題

木から任意の駅を選ぶ。選んだ駅が誘導する連結成分数ごとに駅集合の個数を求める。

## API

`induced_tree_region_count_profile(parent, mod)`。法は正の `uint32_t`。空集合に対する `answer[0]` も含む。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

各部分木で「根頂点を選んだか」と成分数を持つ。親と子がどちらも選択済みなら両者の成分がその辺で一つになるので、合計成分数を 1 減らす。他は成分数の単純な和。併合した子の配列は解放するため、生きている配列の大きさは互いに素な部分木の合計程度。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InducedTreeRegionCountProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((induced_tree_region_count_profile({-1,0,1},100)==std::vector<std::uint32_t>{1,6,1,0}));
}
~~~
{% endraw %}
