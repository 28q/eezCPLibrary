---
title: 各都市の道路本数上限を守る全域木の最大直径を構成する
documentation_of: ../../daily/algorithm/DegreeCappedLongestRoadTree.hpp
---

## 問題

各都市の次数上限から、許される連結な道路網で直径を最大にする木の辺列を返す。

## API

`degree_capped_longest_road_tree(cap)`。各次数上限は非負整数。`optional<DegreeCappedRoadPlan>` の `.diameter`, `.edges` を返す。空・単頂点の直径は 0、$N>1$ で孤立必須なら不可能。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

直径をなす道の内部には、上限が 2 以上の都市しか置けない。これらをすべて一列に並べ、両端には可能なら上限 1 の都市を一つずつ置く。これで道に使える頂点数の上界に達する。他の上限 1 の都市は残る枠へ葉として接続する。枠が不足する場合は、どの連結グラフでも必要な次数和に足りない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DegreeCappedLongestRoadTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=degree_capped_longest_road_tree({1,3,2,1,1});
    assert(r && r->diameter==3 && r->edges.size()==4);
}
~~~
{% endraw %}
