---
title: 区間列の順次訪問における最大移動距離の最小化
documentation_of: ../../daily/algorithm/IntervalWaypointLeaps.hpp
---

## 問題

整数の出発位置と閉区間列に対し各区間から1点ずつ順番に訪れる。1回当たりの移動幅の最大値を最小化する。

## API

`interval_waypoint_leaps(start,windows)` は最小の最大幅 step と訪問位置 positionsを返す。

座標は int、距離は64ビット。区間順は固定。

## 計算量

N は区間数、U は int 座標域の幅。 時間 $O(N\log U)$、領域 $O(N)$。

## なぜ正しいか

幅を固定すると次の到達集合は、前の到達区間を両側へその幅だけ広げて次の区間と交差したもの。可否は単調で、最適幅で後ろから代表点を復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalWaypointLeaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=interval_waypoint_leaps(0,std::vector<std::pair<int,int>>{ {2,3},{6,8} }); assert(r.step==3);
}
~~~
{% endraw %}
