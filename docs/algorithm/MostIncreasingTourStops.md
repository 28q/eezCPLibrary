---
title: 一本道の途中を飛ばして昇順に立ち寄る最大駅数
documentation_of: ../../daily/algorithm/MostIncreasingTourStops.hpp
---

## 問題

各駅に値のある木で一本の有向き単純路を選び、その上で任意に駅を飛ばして立ち寄る。訪問値が狭義昇順になる最大件数と訪問駅列を求める。

## API

`most_increasing_tour_stops(parent,value)`。木上の路は任意の向きで選べる。駅値は符号付き 64 bit、等しい値は連続採用できない。

## 計算量

時間 $O(N^2\log N)$、空間 $O(N)$。

## なぜ正しいか

各駅を始点にして木を深さ優先でたどる。現在の道に対する LIS の末尾最小値列を一点更新し、帰りがけに復元すれば、その始点からの全ての単純路を調べられる。最長を達成した始終点の道だけをもう一度走査して、各更新の前駆をたどる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MostIncreasingTourStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=most_increasing_tour_stops({-1,0,1},{4,2,1});
    assert((q==std::vector<int>{2,1,0}));
}
~~~
{% endraw %}
