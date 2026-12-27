---
title: 列ごとの通行可能な高さ区間から二点間距離を引く
documentation_of: ../../daily/algorithm/VerticalCorridorDistance.hpp
---

列ごとに通れる整数高さの閉区間があり、隣同士の区間は交わる。上下左右に一歩ずつ進むとき、指定した二点間の最短距離を繰り返し求める。

## API

`VerticalCorridorDistance index(intervals); index.distance(column1, height1, column2, height2)`。高さは int、結果は int64。区間外の端点は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VerticalCorridorDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    VerticalCorridorDistance index({{0,4},{2,2},{0,5}});
    assert(index.distance(2,4,0,0)==6);
}
~~~
{% endraw %}

## 正当性

余分な左右往復は取り除ける。連続する高さ制限の共通部分が空でなければ、その区間を一度通る条件に縮約できる。共通部分が切れるところでは左右区間の最も近い端点を通るのが最適なので、最適入口・出口とその間の固定移動量に縮約する。これらを順序を保って結合し、最後に水平距離を加える。

## 計算量・制約

前処理時間・空間 $O(N)$。問い合わせ $O(\log N)$。
