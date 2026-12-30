---
title: 四近傍の空領域の反復拡張で指定二セルが連結する最早時刻
documentation_of: ../../daily/algorithm/ThawingSwanMeeting.hpp
---

水または氷のセルからなる長方形がある。水に四近傍で接する氷は1日で一斉に水になる。2羽の白鳥が水だけを歩いて出会える最初の日を求める。

## API

`thawing_swan_meeting(g,a,b)`。水は0、氷は1。両端は水とする。毎日任意距離を泳げる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThawingSwanMeeting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(thawing_swan_meeting({"01110"},{0,0},{0,4})==2);
}
~~~
{% endraw %}

## 正当性

現在時刻の水と、ちょうど次に融ける氷を2本のキューで区別する。1羽目からの探索も水には直ちに、氷の境界には翌日進める形で2段階にする。その日到達できる水をすべて調べてから次の融解層へ進むので、2羽目に初めて届いた日が最少。

## 計算量・制約

時間・領域 $O(HW)$。
