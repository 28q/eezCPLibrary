---
title: 辺重み和上限付きDAGの始点終点間最大頂点数パス
documentation_of: ../../daily/algorithm/BudgetedDagShowplaceItinerary.hpp
---

## 問題

非負の移動時間が付いた有向非巡回網と締切が与えられる。始点から終点へ移動する行程のうち、締切内の訪問駅数が最大の行程を求める。

## API

`BudgetedDagShowplaceItinerary::best(n,arcs,s,t,budget,max_cells=32000000)` は `optional<Plan{time,stations}>`。道路 `Arc{u,v,time}` の時間は `uint32_t`。無効な DAG は `invalid_argument`、復元表上限超過は `length_error`。

## 計算量

時間 $O(N(N+M))$、空間 $O(N^2+M)$。

## なぜ正しいか

通過した辺数を一増やすごとに各駅への最短時間を全辺で緩和する。各段の最良の親を保存し、締切内に終点へ届いた最大の段から復元する。DAG では経路の長さが $N-1$ 以下なので全候補を覆う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BudgetedDagShowplaceItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using D=BudgetedDagShowplaceItinerary;
    std::vector<D::Arc> e{{0,2,1},{0,1,2},{1,2,3}};
    auto z=D::best(3,e,0,2,5);
    assert(z && z->stations.size()==3 && z->time==5);
}
~~~
{% endraw %}
