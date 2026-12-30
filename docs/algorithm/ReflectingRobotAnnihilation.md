---
title: 線分上の等速点の端点反射・整数時刻衝突消滅の時刻
documentation_of: ../../daily/algorithm/ReflectingRobotAnnihilation.hpp
---

## 問題

線分の内側にあるロボットが左右へ1ずつ進み壁で反射する。同じ整数時刻に同じ座標に着くと消える。各個体が消える時刻を求める。

## API

`reflecting_robot_annihilation(width,x,right)` は消滅時刻列、永遠に残る個体は−1を返す。

初期位置はすべて異なる整数。時刻の間にすれ違っただけでは衝突しない。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

位置の偶奇が違う個体は出会わない。同じ偶奇の内向きの対を先に消去し、残った左向き同士・右向き同士は近い壁側から対にする。端に残る外向きの1対は両壁で折り返して出会う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReflectingRobotAnnihilation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=reflecting_robot_annihilation(10,std::vector<int>{2,6},std::vector<int>{1,0}); assert(a[0]==2 && a[1]==2);
}
~~~
{% endraw %}
