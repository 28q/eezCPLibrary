---
title: 右下経路の連続する印の数とその二乗を全経路で集計する
documentation_of: ../../daily/algorithm/MonotoneMarkedEdgeMoments.hpp
---

左上から右下までの単調路について、隣り合う二マスがともに印なら一回と数える。全経路にわたる経路数・回数の総和・二乗の総和を法 mod で求める。

## API

`monotone_marked_edge_moments(mark,mod)`。1は印、0は通常。正の法。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneMarkedEdgeMoments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=monotone_marked_edge_moments({"11","01"},100); assert(v[0]==2 && v[1]==2 && v[2]==4);
}
~~~
{% endraw %}

## 正当性

延長でスコアが δ 増えるなら二乗は 2δs+δ² 増える。各セルへの到達数、一次和、二次和の三値にこの更新をかけ、上と左の寄与を足せば全ての路を一度ずつ数える。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
