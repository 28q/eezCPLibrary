---
title: 障害物で遮られる四方向灯の照明域と追加灯の最適位置
documentation_of: ../../daily/algorithm/BlockedRoomLampSight.hpp
---

壁と床、設置済みの灯りを与える。各灯りは壁まで四方向を照らす。現在の照明域を求め、さらに空いている床に1灯を追加して新しく照らせる最大セル数とその位置を求める。

## API

`blocked_room_lamp_sight(g)`。#は壁、.は空き床、Lは既設灯。壁は照明盤では0。未使用の設置場所がなければ position は空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BlockedRoomLampSight.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=blocked_room_lamp_sight({"..L",".#.","..."});
    assert(p.gain==3&&p.position);
}
~~~
{% endraw %}

## 正当性

各行・列で壁に挟まれた連続区間を同定する。そこに既設灯があれば区間全体が明るい。空き床に置く新灯の増分は、属する横と縦の区間の未点灯数の和から、二重に数えた自身を引いたもの。

## 計算量・制約

時間・領域 $O(HW)$。
