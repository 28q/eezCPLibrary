---
title: 全ウェイポイントを往来できる最小の高低差制限
documentation_of: ../../daily/algorithm/SkiWaypointThreshold.hpp
---

標高盤と複数の必須地点に対し、高低差が D 以下の隣接セルだけを移動してすべての必須地点を往来できるような最小 D を求める。

## API

`ski_waypoint_threshold(a,points)`。必須地点は重複可。異なる地点が1個以下なら0。標高に負も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SkiWaypointThreshold.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(ski_waypoint_threshold({{1,7,3}},{{0,0},{0,2}})==6);
}
~~~
{% endraw %}

## 正当性

各辺の重みを両端の絶対標高差とする。重みの昇順に辺を追加し、成分内の必須地点数を管理すると、初めて総数がそろった時の重みが最小の許容値になる。標高自体が低い順ではない点に注意する。

## 計算量・制約

$N=HW$、指定数 $P$ として時間 $O(N\log N+P)$、領域 $O(N)$。
