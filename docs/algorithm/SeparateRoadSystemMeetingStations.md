---
title: 別々のグラフの二始点からの距離和が最小の全頂点
documentation_of: ../../daily/algorithm/SeparateRoadSystemMeetingStations.hpp
---

## 問題

二人に異なる使用可能な有向道路網と出発駅が与えられる。二人の移動費用の和が最小となる合流駅をすべて求める。

## API

`SeparateRoadSystemMeetingStations::best(n,first,second,s,t)`。`Arc{from,to,cost}` は有向で `uint32_t` の非負料金を持つ。両者は独立に移動でき、待ち時間の費用はない。駅番号は 0 始まり。

## 計算量

二網の合計辺数を $M$ として時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

合流する頂点を固定すると、二人の移動は独立で、それぞれ自分の網で最安の経路を採ればよい。各始点から別々に距離を求め、両者から届く全駅で和を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SeparateRoadSystemMeetingStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=SeparateRoadSystemMeetingStations;
    std::vector<A::Arc> x{{0,2,3}},y{{1,2,4}};
    auto z=A::best(3,x,y,0,1);
    assert(z && z->cost==7 && z->stations==std::vector<int>({2}));
}
~~~
{% endraw %}
