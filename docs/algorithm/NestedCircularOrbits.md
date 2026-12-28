---
title: 入れ子の円軌道を持つ全ての天体の位置を時刻ごとに求める
documentation_of: ../../daily/algorithm/NestedCircularOrbits.hpp
---

親の中心を回る子、その子を回る孫、という円軌道の列を与える。時刻0に各半径が正のx方向を向くとき、指定時刻で各天体の絶対座標を求める。

## API

`nested_circular_orbits(orbits,time)`。半径、正の周期は整数。逆の時刻も可。全軌道の角速度は固定座標系基準。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NestedCircularOrbits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=nested_circular_orbits({{2,4},{1,2}},2);assert(std::abs(v.back().real()+1)<1e-9L);
}
~~~
{% endraw %}

## 正当性

各相対位置は半径に回転角2π(T mod 周期)/周期の単位ベクトルを掛けたもの。木が鎖なので、根からの位置はこれらの累積和。

## 計算量・制約

天体数 $N$ に対し時間・出力空間 $O(N)$。
