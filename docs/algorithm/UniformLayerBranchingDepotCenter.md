---
title: 全葉の深さ一定・内部頂点の子数下限を満たす木の根
documentation_of: ../../daily/algorithm/UniformLayerBranchingDepotCenter.hpp
---

## 問題

木に対し、ある駅を根にするとすべての葉が指定した深さにあり、各内部駅が指定数以上の子を持つか判定し、可能なら中心を返す。

## API

`UniformLayerBranchingDepotCenter::find(parent,layers,minimum_children=3)` は根にすべき駅を返す。$layers\ge1$、$minimum\_children\ge2$。入力の `-1` が示す根は、答えの中心とは限らない。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

成立するなら最上位の異なる枝に深度 $k$ の葉が存在し、直径は $2k$。中心はどの直径の中点とも一致する。直径端から距離 $k$ の中点を得て根とし、深さと子数をすべての駅で直接検査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformLayerBranchingDepotCenter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,2,-1,2};
    assert(UniformLayerBranchingDepotCenter::find(p,1)==2);
}
~~~
{% endraw %}
