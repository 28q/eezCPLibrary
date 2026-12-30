---
title: 容量付き時刻順割当に追加できる要素の最遅到着時刻
documentation_of: ../../daily/algorithm/LatestPassengerBoarding.hpp
---

## 問題

各便の発車時刻、共通定員、既存客の相異なる到着時刻に対し、既存客と同時刻を避けて乗車できる追加客の最も遅い時刻を求める。

## API

`latest_passenger_boarding(departures,passengers,capacity,earliest=0)` は最遅の時刻、下限以降になければ `nullopt`を返す。

時刻は整数。各便は到着順に定員まで乗せる。同時刻の発車可。

## 計算量

B はバス数、N は既存客数。 時間 $O(B\log B+N\log N)$、領域 $O(B+N)$。

## なぜ正しいか

最後の便に余裕があれば発車時刻、満員なら最後に乗れた客の直前が候補上限。その時刻以下で既存客がいない最大時刻を後ろ向きに探す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LatestPassengerBoarding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=latest_passenger_boarding({10,20},{2,17,18,19},2); assert(t && *t==16);
}
~~~
{% endraw %}
