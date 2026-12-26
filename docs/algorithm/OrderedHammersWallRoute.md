---
title: 対応するハンマーを拾いながら数直線の壁を越えてゴールへ向かう
documentation_of: ../../daily/algorithm/OrderedHammersWallRoute.hpp
---

## 問題

通過には専用ハンマーを要する壁と道具の座標から、始点0から目的地への最短歩行距離を求める。

## API

`ordered_hammers_wall_route(goal, wall, hammer)`。すべての座標は `int32_t`、0・目標・全道具・全壁は相異なる。壁と道具の同じ添字は対応する。

## 計算量

$N$ 組に対して時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

一度でも通った座標の集合は原点を含む区間である。新しい壁へ進めるのは、対応する道具の位置が現在の区間に入っている場合だけ。区間のどちらの端にいるかを分け、未訪問の隣の位置へ区間を広げる。端を往復する費用は座標差で完全に決まる。長さごとに隣の層だけを持てばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedHammersWallRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ordered_hammers_wall_route(6,{3},{-2})==10);
    assert(!ordered_hammers_wall_route(6,{3},{5}));
}
~~~
{% endraw %}
