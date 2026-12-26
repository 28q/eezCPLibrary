---
title: 正得点の格子を左上から右下へ重複なしで巡る最大得点経路
documentation_of: ../../daily/algorithm/CornerCoasterTour.hpp
---

全セルに正の得点がある長方形で、左上から右下まで上下左右に移動し各セルを高々一度訪問する。総得点が最大となる移動列を構成する。

## API

`corner_coaster_tour(a)`。方向文字 U,R,D,L。得点には出発・到着セルを含む。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerCoasterTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=corner_coaster_tour({{5,2},{4,3}});
    assert(t.score==12 && t.moves=="DR");
}
~~~
{% endraw %}

## 正当性

一辺が奇数なら蛇行で全域を覆える。両辺が偶数のとき両端は同色なので、逆色セルを最低1個外す必要がある。その色で最安のセルを選び、対象外の2行帯を蛇行し、対象帯では2列ずつジグザグに通ることでその1セルだけを避けられる。

## 計算量・制約

時間 $O(HW)$、移動列以外の補助領域 $O(1)$。
