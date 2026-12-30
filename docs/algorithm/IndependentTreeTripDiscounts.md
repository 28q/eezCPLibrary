---
title: 木の独立頂点集合の通過費半減による全指定経路費用最小化
documentation_of: ../../daily/algorithm/IndependentTreeTripDiscounts.hpp
---

## 問題

木の頂点別料金と複数の旅程に対し、隣接しない頂点で恒久的に半額にできるとき、全旅程合計の最少費用を求める。

## API

`independent_tree_trip_discounts(parent, fee, trips)` は `{cost, discounted}` を返す。各旅程は両端を含む単純路。`uint32_t` の料金の半額は切り捨て、割引は全旅程で共通。中間の料金和が `uint64_t` を超えた場合は例外。

## 計算量

$N$ 都市、$Q$ 旅程に対して時間 $O((N+Q)\alpha(N))$、空間 $O(N+Q)$。

## なぜ正しいか

旅程 $(a,b)$ ごとに両端へ $+1$、最小共通祖先とその親へ $-1$ して部分木和を取ると各都市の通過回数になる。割引した親の子は定価、定価の親の子は安い側を自由に選べる。部分木 DP の二状態で総料金が最小の割引独立集合を構成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IndependentTreeTripDiscounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=independent_tree_trip_discounts({-1,0,1},{4,2,4},{{0,2},{0,0}});
    assert(p.cost==8 && p.discounted==std::vector<int>({0,2}));
}
~~~
{% endraw %}
