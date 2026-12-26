---
title: 互い違いの横長タイルで辺を渡る最少回数
documentation_of: ../../daily/algorithm/BrickFloorTileDistance.hpp
---

無限の整数格子の各行を2セル横長のタイルで敷き、行ごとに接合部を1セルずらす。タイル内移動は無料、隣接タイルへの移動に1を払うときの指定2セル間の最少料金を求める。

## API

`brick_floor_tile_distance(x1,y1,x2,y2)`。左端座標 x は x+y が偶数。各座標は絶対値が 10^18 以下の整数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BrickFloorTileDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(brick_floor_tile_distance(0,0,1,0)==0);
    assert(brick_floor_tile_distance(-2,0,2,0)==2);
}
~~~
{% endraw %}

## 正当性

両端をそれぞれのタイルの左半分へ正規化する。上下に1段進むたび左右へ1ずつ自由にタイル左端をずらせる。横差が縦差以内なら縦移動だけでよく、それ以上は差の超過分を2ずつ進む水平移動で補う。タイル単位の1手が動かせる距離からこれは下界でもある。

## 計算量・制約

時間・領域 $O(1)$。
