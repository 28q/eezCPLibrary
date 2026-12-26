---
title: 壁に遮られる三方向の長い移動で右下に着く経路を数える
documentation_of: ../../daily/algorithm/ThreeRayQueenPathCount.hpp
---

格子上で右・下・右下へ、壁を通らず好きな正の距離だけ伸びる操作を1手とする。左上から右下へ行く手順数を求める。

## API

`three_ray_queen_path_count(wall,mod)`。壁は1、床は0。開始または終点に壁があれば0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRayQueenPathCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(three_ray_queen_path_count({"00","00"},97)==3);
}
~~~
{% endraw %}

## 正当性

同じ行・列・斜線上で最後の壁以降の経路数の累積を保つと、直前にいた位置からの寄与を三つの和として得る。壁で三方向の累積を切る。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
