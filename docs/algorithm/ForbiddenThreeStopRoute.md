---
title: 指定の三都市連続訪問を避ける最短の旅程
documentation_of: ../../daily/algorithm/ForbiddenThreeStopRoute.hpp
---

## 問題

無向道路と通行禁止の順序付き三都市列のリストに対し、そのどれも連続して現れない最短経路を構成する。

## API

`forbidden_three_stop_route(n, roads, forbidden, s, t)`。道路は無向で自己ループなし、禁則は順序付き `(a,b,c)`。重複入力を許す。返す都市列の長さから 1 を引くと手数。

## 計算量

$M$ 本の道路、$F$ 個の禁則で時間 $O(N+M\log(M+2)+(M+F)\log(F+2))$、空間 $O(N+M+F)$。

## なぜ正しいか

状態は直前の都市と現在の都市。BFS で現在都市ごとに未発見の次状態のリストを走査する。許される三つ組なら、その次状態を初めて最短で発見したのでリストから永久に除く。除けない一回には、異なる順序付き禁止三つ組が一つ対応する。こうして高次数の都市でも全二段経路を列挙しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForbiddenThreeStopRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=forbidden_three_stop_route(4,{{0,1},{1,3},{0,2},{2,3}},{{0,1,3}},0,3);
    assert(r && *r==std::vector<int>({0,2,3}));
}
~~~
{% endraw %}
