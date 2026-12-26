---
title: 二つの旅程の上限手数を同時に保って道路を最多廃止する
documentation_of: ../../daily/algorithm/TwoCappedRouteRoadRetention.hpp
---

## 問題

無向道路と二組の始終点・距離上限から、両方の旅程を守って削除できる道路の最大本数を求める。

## API

`two_capped_route_road_retention(n, roads, p, q, max_cells=12000000)`。`CappedCityJourney{from,to,limit}` の上限は使う辺数。もともと両旅程が実現不能なら `nullopt`。

## 計算量

$N$ 都市・$M$ 道路で時間 $O(N(N+M))$、空間 $O(N^2+M)$。

## なぜ正しいか

二本の残す経路は、共通部分を一本の連続区間にできる。共通頂点間の二つの部分道が異なるなら、短い方を両方で使えば距離上限を悪化させず、辺の和集合も増えない。共通区間の両端を全頂点から選び、両旅程で同じ向き・反対向きの双方を試す。連結区間を最短路に縮めて、二つの経路長の和から共有距離を一度引く。共有しない候補も含めて最小の保存本数を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoCappedRouteRoadRetention.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(two_capped_route_road_retention(4,{{0,1},{1,2},{2,3},{0,3}},{0,2,2},{1,3,2})==1);
}
~~~
{% endraw %}
