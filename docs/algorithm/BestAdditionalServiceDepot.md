---
title: 一拠点追加で全頂点から最近傍拠点への最大距離を最小化
documentation_of: ../../daily/algorithm/BestAdditionalServiceDepot.hpp
---

## 問題

無向道路網と既存拠点が与えられる。一駅を拠点として追加し、各駅から最寄りの拠点への距離の最大値を最小化する。

## API

`BestAdditionalServiceDepot::choose(n,roads,existing)`。無向 `Road{u,v,length}`、料金は `uint32_t`。既存拠点への重複設置、既存集合が空の場合も許す。どの追加位置でも全駅を覆えない場合は `nullopt`。

## 計算量

時間 $O(N(N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

既存集合までの最短距離は全拠点を始点にした探索で得られる。新設候補を一つ固定し、各駅で既存距離と候補までの距離の小さい方を採用する。その最大値を全候補で比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BestAdditionalServiceDepot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=BestAdditionalServiceDepot;
    std::vector<F::Road> r{{0,1,1},{1,2,1},{2,3,1}};
    auto z=F::choose(4,r,{0});
    assert(z && z->station==2 && z->radius==1);
}
~~~
{% endraw %}
