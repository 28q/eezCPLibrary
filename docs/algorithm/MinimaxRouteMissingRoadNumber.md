---
title: 木の辺への順列割当で全単純路 MEX の最大値を最小化
documentation_of: ../../daily/algorithm/MinimaxRouteMissingRoadNumber.hpp
---

## 問題

木の辺に 0 から辺数未満の整数を重複なく割り当てる。全ての単純路に関する辺番号 MEX の最大値を最小にする番号付けを求める。

## API

`minimax_route_missing_road_number(parent)`。根の指定は結果の辺の表現にのみ用いる。辺数 0 の最大 MEX は 0。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

道なら両端を結ぶ路が全番号を使う。一方、分岐駅があれば、その異なる 3 本の辺に 0, 1, 2 を付ける。単純路は同じ駅で 3 本とも通れないので最大 MEX は 2 以下。どの二辺にも両方を通る単純路があり、0 と 1 の両方を含められるため下界も 2。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimaxRouteMissingRoadNumber.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [worst,l]=minimax_route_missing_road_number({-1,0,0,0});
    assert(worst==2 && l[0]==-1);
}
~~~
{% endraw %}
