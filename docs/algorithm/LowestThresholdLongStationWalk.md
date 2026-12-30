---
title: ちょうど K 頂点を記録する歩道の最大頂点重み最小化
documentation_of: ../../daily/algorithm/LowestThresholdLongStationWalk.hpp
---

## 問題

駅に値が付いた有向網が与えられる。通過する駅値の最大ができるだけ小さいように、任意の始点からちょうど $K$ 駅を記録した歩行を選ぶときの最小上限を求める。

## API

`minimum(value, road, k)`。各駅値は符号付き整数、$K$ は正の 64 ビット値。$K$ は辺数ではなく始点も含む訪問数。再訪可。空の網や実現不能の場合は `nullopt`。

## 計算量

時間 $O((N+M)\log N)$、空間 $O(N+M)$。

## なぜ正しいか

駅値の上限を上げるほど使える駅は増える。ある上限で誘導したグラフに閉路があれば、閉路から歩き始めて何駅でも記録できる。閉路がなければトポロジカル順に最長路の頂点数を求める。いずれかで $K$ 駅に達したらちょうどそこで止まれる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LowestThresholdLongStationWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LowestThresholdLongStationWalk;std::vector<int> v{5,1,2};std::vector<P::Arc> e{{1,2},{2,1}};
    assert(P::minimum(v,e,1000000000000ULL)==2);
}
~~~
{% endraw %}
