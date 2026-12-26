---
title: 一定歩数ごとに着地料金を払う最短路
documentation_of: ../../daily/algorithm/PeriodicGrassTollRoute.hpp
---

非負の料金表と正の周期 P に対し、上下左右の各移動に一定費用を払い、さらに P の倍数歩目には移動先の料金を払う。指定点間の最少費用を求める。

## API

`periodic_grass_toll_route(fee, start, goal, step, period)`。経過0歩では開始料金を払わない。各料金と移動費は非負 int32。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicGrassTollRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(periodic_grass_toll_route({{8,3,5}},{0,0},{0,2},2,2)==9);
}
~~~
{% endraw %}

## 正当性

現在地と歩数の P による剰余が分かれば次の費用は確定する。非負の重みを持つこの状態グラフで Dijkstra 法を行う。

## 計算量・制約

$V=HWP$ として時間 $O(V\log V)$、空間 $O(V)$。状態数は int の範囲に制限する。
