---
title: 列ごとに最上の魚を釣り、反射移動後は最大魚だけ残す
documentation_of: ../../daily/algorithm/ReflectingLakeHarvest.hpp
---

釣り人が左から右へ一列ずつ進み、その列の最上段の魚を1匹釣る。各魚は指定速度で壁で反射しながら移動し、同じセルで出会うと最大魚のみが残る。釣った魚の大きさの和を求める。

## API

`reflecting_lake_harvest(h,w,fish)`。向きは0,1,2,3が上,右,下,左。速度は非負64ビット。サイズは相異なる正整数。異なる魚の開始点は互いに異なる。長さ1の軸の移動はその場にとどまる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ReflectingLakeHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(reflecting_lake_harvest(2,2,{{{1,0},0,0,3},{{0,1},2,1,7}})==10);
}
~~~
{% endraw %}

## 正当性

長さ L の軸の反射位置を長さ 2(L−1) の往復周期上の位置で表す。速度を周期で割った余りを加え、後半を折り返せば1回の移動が定数時間。捕獲を先に行い、全魚が移動した後の各着地セルで最大を選ぶため移動順に依存しない。

## 計算量・制約

$F$ 匹、$W$ 列、$N=HW$ セル。時間 $O(WN+F\log F)$、領域 $O(N+F)$。
