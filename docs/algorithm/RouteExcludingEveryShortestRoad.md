---
title: 全最短路に含まれる辺を除いた最短迂回路
documentation_of: ../../daily/algorithm/RouteExcludingEveryShortestRoad.hpp
---

## 問題

正の長さを持つ有向網が与えられる。指定駅間のどれかの最短路に使われる道路をすべて同時に外し、その後の最短距離を求める。

## API

`RouteExcludingEveryShortestRoad::solve(n,arcs,s,t)` は `{removed,distance}` を返す。`Arc{u,v,length}` は有向で長さは正の `uint32_t`。並列辺は入力番号で区別する。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

道路 $u\to v$ が最短路上にあるのは、始点から $u$ までと $v$ から終点までの最短距離に辺長を足した値が始終点の最短距離と一致するときに限る。辺長が正なのでこの連結に閉路は生じない。該当する全辺を一度に除いた網上で再び最短路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RouteExcludingEveryShortestRoad.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=RouteExcludingEveryShortestRoad;
    std::vector<A::Arc> e{{0,1,1},{1,2,1},{0,2,4}};
    auto r=A::solve(3,e,0,2);
    assert(r.removed.size()==2 && r.distance==4);
}
~~~
{% endraw %}
