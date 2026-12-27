---
title: 前向き路線における総便益対総費用比の最大化
documentation_of: ../../daily/algorithm/DagTotalBenefitPriceRoute.hpp
---

## 問題

番号の増加方向に進む各区間の便益と正の費用が与えられる。指定駅間の経路の総便益を総費用で割った最大値を求める。

## API

`maximum(n, edges, s, t, rounds=80)`。`Edge{from,to,benefit,price}` は $from<to$、費用正、便益非負。$s<t$。`long double` の二分探索による近似であり、厳密分数ではない。

## 計算量

反復回数 $I$ として時間 $O((N+M)I)$、空間 $O(N+M)$。

## なぜ正しいか

試行比率を $r$ として各辺を便益から $r$ 倍の費用を引いた実数に置き換える。経路の総和が非負ならその経路の比率は $r$ 以上で、正の費用によりこの判定は単調。頂点番号順の最長路 DP で判定し、最も大きな比率を二分探索する。全辺の便益費用比の最大値が上界。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DagTotalBenefitPriceRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=DagTotalBenefitPriceRoute;std::vector<P::Edge> e{{0,1,5,1},{1,2,1,1},{0,2,8,3}};
    auto a=P::maximum(3,e,0,2);assert(a && *a>2.999L && *a<3.001L);
}
~~~
{% endraw %}
