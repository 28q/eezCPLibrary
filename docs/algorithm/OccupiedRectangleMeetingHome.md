---
title: 住宅長方形の実在する家から総移動距離最小の集合場所を選ぶ
documentation_of: ../../daily/algorithm/OccupiedRectangleMeetingHome.hpp
---

重ならない閉整数長方形内の各格子点に一世帯ずつ住む。参加者宅のうち全世帯からのマンハッタン距離の和が最小で、同点時は座標辞書順が最小の家を求める。

## API

`occupied_rectangle_meeting_home(blocks)`。座標±10億、合計100万世帯以下。座標軸はx,y。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OccupiedRectangleMeetingHome.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=occupied_rectangle_meeting_home({{0,0,2,2}});assert(z.x==1&&z.y==1&&z.distance==12);
}
~~~
{% endraw %}

## 正当性

全宅のx,yを別々にソートして前計算し、ある座標で左右の距離和を二分探索する。会場を中央値そのものに固定せず、実在する各候補だけを比べる。

## 計算量・制約

総世帯数を $P$ として時間 $O(P\log P)$、空間 $O(P)$。
