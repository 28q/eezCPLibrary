---
title: 垂直移動を強制する格子で指定セルを通る最少方向反転数
documentation_of: ../../daily/algorithm/InvertedGravityRescue.hpp
---

壁付き格子を下向きの重力で開始する。落下中は落ち続け、支えがあるときだけ横移動または重力反転を行える。目的地を通る最少反転数を求める。

## API

`inverted_gravity_rescue(wall, start, goal)`。壁は1。始終点は盤内の床とする。落下中に目的地を通るだけでもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/InvertedGravityRescue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(inverted_gravity_rescue({"00","11"},{0,0},{0,1})==0);
}
~~~
{% endraw %}

## 正当性

位置と重力方向を頂点にする。落下・横移動の辺は0、反転の辺は1なので0–1 BFSで最小化できる。

## 計算量・制約

時間・空間とも $O(HW)$。
