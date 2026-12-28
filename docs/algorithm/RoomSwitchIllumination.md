---
title: 訪問した部屋のスイッチで到達範囲を拡げる
documentation_of: ../../daily/algorithm/RoomSwitchIllumination.hpp
---

左上だけ点灯した長方形の部屋があり、点灯した隣室間を歩ける。訪れた部屋のスイッチで任意の指定室を点灯できるとき、点灯可能な全室と訪問可能な全室を求める。

カタログでは一般グラフ向けの[共通操作](SwitchLitRoomAccess.hpp.html)に統合した。この盤面専用APIと例は従来どおり利用できる。

## API

`room_switch_illumination(h,w,switches)`。各組はスイッチのある部屋と点灯先。点灯だけを行い、消灯しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RoomSwitchIllumination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=room_switch_illumination(2,3,{{{0,0},{1,2}}});
    assert(a.lit[1][2]=='1'&&a.visited[1][2]=='0');
}
~~~
{% endraw %}

## 正当性

訪れた部屋の未処理スイッチをすべて点けて損はない。新たに点いた部屋が既訪問室に隣接している場合、また後から既訪問室に隣接する場合の両方で訪問待ちに追加する。訪問処理が止まると実行可能な点灯や移動が残らない。

## 計算量・制約

$S$ 個のスイッチで時間・領域 $O(HW+S)$。
