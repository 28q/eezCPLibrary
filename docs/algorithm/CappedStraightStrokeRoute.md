---
title: 壁を越えず一手で K マスまで直進する最短経路
documentation_of: ../../daily/algorithm/CappedStraightStrokeRoute.hpp
---

壁付き長方形で、毎手一方向へ1〜Kセル移動し、途中で壁を越えることはできない。好きな位置で停止できるとき、始点から終点への最少手数と停止位置を求める。

## API

`capped_straight_stroke_route(g,start,goal,k)`。床は .、壁は #。Kは正。滑り切る必要はない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CappedStraightStrokeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=capped_straight_stroke_route({"...."},{0,0},{0,3},2);
    assert(a&&a->size()==3);
}
~~~
{% endraw %}

## 正当性

BFSで現在地点と同じ壁区間・距離 K 以内の全未訪問セルを同じ層に追加する。行と列の両方の未訪問集合からその時点で消せば、後続の展開で長い区間を繰り返し走査せずに済む。

## 計算量・制約

$N=HW$ で時間 $O(N\log N)$、領域 $O(N)$。
