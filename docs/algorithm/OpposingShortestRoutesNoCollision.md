---
title: 逆向きに進む二つの最短路が同時刻に交差しない組数
documentation_of: ../../daily/algorithm/OpposingShortestRoutesNoCollision.hpp
---

## 問題

二地点から同時に互いの目的地へ向かう二人に対し、等速でそれぞれ最短路を歩いて駅でも道路の途中でも衝突しない経路対を数える。

## API

`opposing_shortest_routes_no_collision(n, roads, a, b, mod)`。互いに異なる出発駅、正の整数辺長、無向道路。平行道路は別の線路として扱う。到達不能は 0。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最短路上では A からの距離が移動時間と一致するので、対向する二人が会うのは全長の半分の時刻だけ。各経路はちょうど一つの中点駅または中点を内部に持つ道路を通る。同じ中点を通る経路の本数を両端からの最短路数の積で数え、その二乗だけ全組数から引く。正の辺長により同距離辺の数え落としはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OpposingShortestRoutesNoCollision.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(opposing_shortest_routes_no_collision(4,{{0,1,1},{1,3,1},{0,2,1},{2,3,1}},0,3,100)==2);
}
~~~
{% endraw %}
