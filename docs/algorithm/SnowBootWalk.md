---
title: 順序付き閾値・跳躍幅を切り替える一次元最少切替回数
documentation_of: ../../daily/algorithm/SnowBootWalk.hpp
---

## 問題

雪の深さの列と順序付きの長靴に対し、耐雪深と最大歩幅を守って終点に着くために捨てる靴の最少足数を求める。

## API

`snow_boot_walk(tiles,boots)` は最後に使う靴番号、不能なら `nullopt`を返す。

0番から開始。後ろの靴へ飛ばして履き替え可。履き替え地点は脱ぐ靴・履く靴の両方にとって安全でなければならない。

## 計算量

N は地点数、B は靴数。 時間 $O(NB)$、領域 $O(N)$。

## なぜ正しいか

各靴について、それ以前に到達済みの地点で履き替えられる。そこから、その靴で踏める直近の到達地点との距離を照合しながら前向きに閉包を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SnowBootWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=snow_boot_walk(std::vector<int>{0,5,0},std::vector<SnowBoot>{ {0,1},{0,2} }); assert(v && *v==1);
}
~~~
{% endraw %}
