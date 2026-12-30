---
title: 相異なる四頂点 A,B,C,D の三つの最短距離和の最大値
documentation_of: ../../daily/algorithm/FourCityWorldTour.hpp
---

## 問題

有向道路の距離を最短通行本数とし、到達可能な四つの相異なる都市の旅程で三つの区間距離の合計を最大化する。

## API

`four_city_world_tour(n, arcs, max_cells=12000000)`。`optional<WorldTourFour>` の `.cities` は順に訪問する四都市、`.length` は三つの最短距離の合計。始終点の選択は自由。指定の四都市が異なれば、各区間途中の都市が別区間と重複してもよい。

## 計算量

$N$ 都市・$M$ 有向道路で時間 $O(N(N+M))$、空間 $O(N^2+M)$。距離表のセル上限超過は例外。

## なぜ正しいか

全都市から BFS して二点間距離を得る。二つの中間都市 $b,c$ を固定すると、始点 $a$ は $b$ の遠い到着元から、終点 $d$ は $c$ の遠い行先から選べる。$b$ 自身を除いた始点候補で使えないのは $c,d$ の高々二つなので上位三つで十分。終点も同様。各中間対についてこの高々 9 組を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FourCityWorldTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=four_city_world_tour(4,{{0,1},{1,2},{2,3}});
    assert(r && r->length==3 && r->cities[0]==0);
}
~~~
{% endraw %}
