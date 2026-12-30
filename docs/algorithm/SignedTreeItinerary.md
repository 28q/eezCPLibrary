---
title: 木の指定経路列の辺通過頻度の符号付き総和の数え上げ
documentation_of: ../../daily/algorithm/SignedTreeItinerary.hpp
---

## 問題

木の辺を赤・青に塗り、与えられた順番に地点間を木の単純路で移動する。赤辺と青辺の累積通過回数の差が目標値になる辺の彩色数を求める。

## API

`signed_tree_itinerary(tree,stops,target,mod,max_target)`。`tree` は前処理済みの `HeavyLightDecomposition`。空経路・未使用辺を許す。法は正の32ビット、DP の片側総和が `max_target` を超えれば `length_error`（不能とはしない）。

## 計算量

地点数 $Q$、頂点数 $N$、小さい側の使用回数和 $S$ として $O(Q\log N+N(S+1))$ 時間、$O(N+S)$ 領域。

## なぜ正しいか

各移動について両端に+1、LCAに−2を加え、子から合計すると、その子の親辺の通過回数になる。全使用回数を $U$ とすると、小さい側の色の使用回数和は $(U-|K|)/2$。その総和を作る辺集合を部分和 DP で数える。使用回数0の辺も独立にどちらの色にもできる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SignedTreeItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    HeavyLightDecomposition t(4,e);
    assert(signed_tree_itinerary(t,std::vector<int>{1,2,1,0,3},0,998244353,100)==2);
}
~~~
{% endraw %}
