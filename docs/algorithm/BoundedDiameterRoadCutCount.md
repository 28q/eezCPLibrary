---
title: 各連結成分の直径が D 以下となる木の辺削除集合数
documentation_of: ../../daily/algorithm/BoundedDiameterRoadCutCount.hpp
---

## 問題

木と直径上限 D に対し、道路を外して各成分の直径を D 以下にする切断集合の個数を求める。

## API

`bounded_diameter_road_cut_count(parent, diameter, mod)`。無重みの木、非負の上限、正の `uint32_t` の法。最少カットを一つ返す `partition_tree_diameter` とは別の計数問題。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

子を順に組み込む。親側・子側の部分木はいずれも内部で上限を満たしており、境界頂点を含む成分の高さだけ残せばよい。辺を切れば親の状態は不変。残すと子側と親側の最長高さの和に 1 を足した値が新たな跨ぎ直径になる。併合する二群のサイズの積の総和は、各頂点対を初めて同群にする時に課金して $O(N^2)$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedDiameterRoadCutCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(bounded_diameter_road_cut_count({-1,0,1},1,100)==3);
}
~~~
{% endraw %}
