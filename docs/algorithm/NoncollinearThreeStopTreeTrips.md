---
title: 木の三頂点のいずれも他二頂点間の経路の内部にない組数
documentation_of: ../../daily/algorithm/NoncollinearThreeStopTreeTrips.hpp
---

## 問題

木の相異なる三駅を選ぶ。どの一駅も残る二駅間の単純路の途中にならない組の総数を求める。

## API

`noncollinear_three_stop_tree_trips(parent)`。戻り値は `uint64_t`、結果がその範囲を超えれば `overflow_error`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

三駅の道が交わる分岐駅は一意である。その駅を除いてできる異なる三成分から一駅ずつ選ぶ場合に限り非共線になる。成分サイズを順に見て、既に見た二成分からの駅対数に新成分サイズを掛ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoncollinearThreeStopTreeTrips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(noncollinear_three_stop_tree_trips({-1,0,0,0,0})==4);
}
~~~
{% endraw %}
