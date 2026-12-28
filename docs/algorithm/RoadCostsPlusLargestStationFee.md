---
title: 道路費の総和と最大の一駅料金を合わせた最小費用
documentation_of: ../../daily/algorithm/RoadCostsPlusLargestStationFee.hpp
---

## 問題

道路ごとの運賃と駅ごとの付加料金が与えられる。各駅対について、道路費の和に経路で最も高い一駅の料金を一度だけ加えた費用の最小値を求める。

## API

`RoadCostsPlusLargestStationFee::costs(fee,roads)` は `vector<vector<int64_t>>`。`Road{u,v,cost}` は無向。駅・道路料金は `uint32_t`。同一駅の費用はその駅の料金。

## 計算量

時間 $O(N^3+M)$、空間 $O(N^2)$。

## なぜ正しいか

経由を許す駅を駅料金の昇順に増やし、道路費の最短値を更新する。新たな経由駅の料金と両端料金の最大を加えて答え候補にする。任意の最適行程について、その最も高い経由駅が許された段階で候補費用は最適値以下になり、元の経路より安く誤評価することもない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadCostsPlusLargestStationFee.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=RoadCostsPlusLargestStationFee;
    std::vector<std::uint32_t> f{2,20,5};
    std::vector<A::Road> e{{0,1,1},{1,2,1},{0,2,9}};
    assert(A::costs(f,e)[0][2]==14);
}
~~~
{% endraw %}
