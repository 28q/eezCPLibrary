---
title: 同時に広がる複数の色を到着時刻と同着優先順で塗り分ける
documentation_of: ../../daily/algorithm/PriorityColorFlood.hpp
---

各初期色セルから四方へ一歩ずつ同時に塗り広げる。最初に到達した色で確定し、同じ時刻なら大きい色番号が勝つ。全セルの確定色とその時刻を求める。

## API

`priority_color_flood(h,w,sources)`。同一セルの初期色は最大値を採用する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityColorFlood.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<FloodSource>v{{{0,0},2},{{0,2},7}}; auto z=priority_color_flood(1,3,v); assert(z.color[0][1]==7 && z.time[0][1]==1);
}
~~~
{% endraw %}

## 正当性

種を色降順に並べてから一つのBFSに入れる。各距離層でも親の色の降順で発見するため、先着が最短かつ同着中の最大色となる。

## 計算量・制約

$S$ 色源、$V=HW$ として時間 $O(V+S\log S)$、空間 $O(V+S)$。
