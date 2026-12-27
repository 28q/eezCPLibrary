---
title: 各曜日の道路を閉路なしにする最少曜日割当
documentation_of: ../../daily/algorithm/MinimumAcyclicRoadCalendar.hpp
---

## 問題

有向道路に曜日を割り当て、同一曜日の道路だけでは有向閉路を作れないようにする。最少曜日数と割当を求める。

## API

`minimum_acyclic_road_calendar(n,arcs)`。有向道路の並行は許す。道路なしなら空の 0 日計画。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

全体が DAG なら同じ曜日でよい。そうでなければ少なくとも二日必要。駅を番号順に並べ、番号が増える道路は 1 日目、減る道路は 2 日目とすれば、各曜日の向きは単調で閉路はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumAcyclicRoadCalendar.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=minimum_acyclic_road_calendar(3,{{0,1},{1,2},{2,0}});
    assert(r && r->first==2 && r->second.size()==3);
}
~~~
{% endraw %}
