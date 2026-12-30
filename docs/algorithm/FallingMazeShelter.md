---
title: 時刻ごとに一行下降する障害物を避ける格子到達判定
documentation_of: ../../daily/algorithm/FallingMazeShelter.hpp
---

毎手8近傍に移動または停止した後に壁が全て一行落ちる。移動前後の壁に当たらず指定点に到達できるかを求める。

## API

`falling_maze_shelter(walls,start,goal)`。床0・壁1。盤外に落ちた壁は再登場しない。目的地でもその手の壁落下を耐える必要がある。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingMazeShelter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(falling_maze_shelter({"00","00"},{1,0},{0,1}));
}
~~~
{% endraw %}

## 正当性

時刻 t の壁は初期の同行列を t 行ずらしたもの。1層ずつ、移動時と落下後の双方を調べる。H 手生き残れば壁が消えて任意の点に行ける。

## 計算量・制約

時間 $O(H^2W)$、空間 $O(HW)$。
