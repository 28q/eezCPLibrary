---
title: 各交差点の四隅を歩道と時差信号で結ぶ最短到着時刻
documentation_of: ../../daily/algorithm/TimedIntersectionCorners.hpp
---

各交差点の南北青・東西青の継続時間と位相を格子状に与える。横断には青信号中に出発して1、隣接する交差点への歩道には2かかる。都市の南西端から北東端までの最短時間を求める。

## API

`timed_intersection_corners(grid)`。各要素は {南北青長,東西青長,南北青開始の基準時刻}。北の行から順。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TimedIntersectionCorners.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<CornerSignal>> g{{{3,2,10}}}; assert(timed_intersection_corners(g)==4);
}
~~~
{% endraw %}

## 正当性

交差点の四隅を別頂点にする。同一交差点内の辺では周期から最初に横断できる時刻を計算し、異なる交差点へは2を加える。待機可なので早く頂点に到着する状態は遅い状態を支配し、時刻依存 Dijkstra 法でよい。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。各辺長・基準時刻は32ビット整数。
