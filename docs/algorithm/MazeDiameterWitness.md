---
title: 迷路で最短路が最も長い二点と距離を求める
documentation_of: ../../daily/algorithm/MazeDiameterWitness.hpp
---

四近傍の空きマスを始点・終点として自由に選ぶ。互いに到達できる二点間の最短距離の最大値と、その例を求める。

## API

`maze_diameter_witness(walls)`。1は壁。孤立点の直径は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MazeDiameterWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto d=maze_diameter_witness({"001","000"}); assert(d && d->length==3);
}
~~~
{% endraw %}

## 正当性

各空きマスから幅優先探索すれば、到達可能な全終点までの最短距離が確定する。全ての始点について最大を取る。木でないため単なる二回探索では代用しない。

## 計算量・制約

空きマス数 $V$、全マス数 $S=HW$ として時間 $O(S+V^2)$、空間 $O(S)$。
