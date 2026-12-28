---
title: 前進ごとに接地色が変わる一輪車を指定色でゴールさせる
documentation_of: ../../daily/algorithm/ColorWheelMonocycle.hpp
---

壁付き格子で一輪車の向きと車輪の接地色を与える。左右へその場で90度回転するか前進し、前進だけが色を循環させる。終点へ要求色で着く最短時間を求める。

## API

`color_wheel_monocycle(grid,s,t,colors=5,direction=0,initial=0,goal=0)`。向き0,1,2,3は北東南西。#を壁とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColorWheelMonocycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("..."); assert(color_wheel_monocycle(b,{0,0},{0,2},2,1)==2);
}
~~~
{% endraw %}

## 正当性

セル、向き、色が一致すれば以後に可能な行動は同一。回転二通りと前進一通りを単位辺としてBFSすれば最初の目標状態が最短。

## 計算量・制約

$C$ 色なら時間・空間 $O(HWC)$。
