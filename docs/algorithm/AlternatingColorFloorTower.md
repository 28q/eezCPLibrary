---
title: 大きさが厳密に減り、隣接する色が異なる塔をできるだけ高くする
documentation_of: ../../daily/algorithm/AlternatingColorFloorTower.hpp
---

部品には大きさと任意の色がある。下から上へ大きさが厳密に減り、連続する二段の色が異なるよう任意の部分集合を積む。 最大段数と、それを実現する下から上への部品番号を返す。大きさが同じ部品は併用できない。

## API

`alternating_color_floor_tower(floors)`。各要素は(大きさ,色ID)、非負32ビット。部品番号は0始まり。

~~~cpp
#include "daily/algorithm/AlternatingColorFloorTower.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {6,1},{5,3},{5,2},{3,1} };assert(alternating_color_floor_tower(a).size()==3);
}
~~~

## 正当性と計算量

大きさの降順に同サイズをまとめる。ある色を上に足す最長の塔は、直前の色が違う最大の候補で終わっている。全体の上位二つを異色になるように保存すれば十分。同サイズの組を全て問い合わせてから更新して、同じ大きさを重ねない。

時間 $O(N\log N)$、空間 $O(N)$。
