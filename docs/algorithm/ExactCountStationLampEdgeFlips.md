---
title: 辺の両端のビット反転で 1 の個数を K にする構成
documentation_of: ../../daily/algorithm/ExactCountStationLampEdgeFlips.hpp
---

## 問題

全消灯の無向道路網で、道路を一つ選んで両端の駅灯を反転する。ちょうど K 灯を点灯できるか判定し、重複のない道路操作列を求める。

## API

`exact_count_station_lamp_edge_flips(n,edges,k)`。全駅は初期消灯、同一道路を二度使わない。$0\le k\le N$。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

連結成分内で点灯数は常に偶数。逆に成分内の任意の偶数個の駅を点灯させられる。各成分に偶数の目標駅を割り当て、全域木の葉から順に、状態が目標と異なるときだけ親辺を反転する。根も偶奇により最後に一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactCountStationLampEdgeFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=exact_count_station_lamp_edge_flips(3,{{0,1},{1,2}},2);
    assert(z && !z->empty() && !exact_count_station_lamp_edge_flips(3,{{0,1},{1,2}},3));
}
~~~
{% endraw %}
