---
title: 重み未定辺に整数重みを割り当てて指定最短距離を実現する構成
documentation_of: ../../daily/algorithm/TargetShortestRoadSigns.hpp
---

## 問題

複数の重み未定の正重み道路に整数料金を設定し、最短距離を指定値に一致させる。

## API

`fit_shortest_road_length(n,roads,s,t,target)`。`AdjustableRoad{u,v,fare}` の `fare=0` が未設定、正値は固定。`target` は `uint32_t`。返り値の各料金は元の辺順、追加料金は $1$ から $target+1$。到達不能・実現不能は `nullopt`。

## 計算量

未設定辺数を $K$ として時間 $O((K+1)(N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

全未設定辺を目標値より高くしてから、一つずつ料金を 1 に下げる。初めて最短距離が目標以下になったとき、それ以前の経路はすべて目標より長い。したがって目標以下の全経路は今回の辺を通る。正料金なので最短路は単純であり、この辺の料金に不足分を加えると最短距離がちょうど目標になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TargetShortestRoadSigns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<AdjustableRoad> e{{0,1,0},{1,2,3},{0,2,9}};
    auto w=fit_shortest_road_length(3,e,0,2,7);assert(w && (*w)[0]==4);
}
~~~
{% endraw %}
