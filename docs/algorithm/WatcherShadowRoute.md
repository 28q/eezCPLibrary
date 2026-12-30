---
title: 障害物で遮られる方向付き直線を避ける格子最短路
documentation_of: ../../daily/algorithm/WatcherShadowRoute.hpp
---

壁・四方向を向く監視者・出発点・目標がある格子に対し、遮られない視線上のセルには立ち入らずに歩く最少歩数を求める。

## API

`watcher_shadow_route(g)`。床 `.`、壁 `#`、監視者 `^v<>`、`S` と `G` は各1個。壁と全監視者が視線を遮る。始点・終点も監視対象。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WatcherShadowRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(watcher_shadow_route({"S.G","###",">.."})==2);
    assert(watcher_shadow_route({"S>G"})==-1);
}
~~~
{% endraw %}

## 正当性

各走査線で最後に見た障害物が走査方向を向く監視者なら次の障害物まで視線上。4方向の和集合を除けば、残った四近傍の単位辺に対するBFSが求める距離を与える。

## 計算量・制約

時間・領域 $O(HW)$。縦横正、セル数は $2^{31}-2$ 以下。
