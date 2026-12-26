---
title: 制限時間内に通過都市料金が最小となる旅程を選ぶ
documentation_of: ../../daily/algorithm/TimeBudgetedCityTolls.hpp
---

## 問題

移動時間のある無向道路と都市別の訪問料金、到着制限時間から両端を含む最安の旅費を求める。

## API

`time_budgeted_city_tolls(fee, roads, s, t, time_limit, max_cells=8000000)`。`TimedTollRoad{a,b,minutes}` の時間は正。出発都市・到着都市を含み、再訪問時も `uint32_t` の都市料金を払う。上限セル数を超えれば `length_error`。

## 計算量

制限時間 $T$、$N$ 都市、$M$ 道路に対し時間 $O((T+1)(N+M))$、空間 $O((T+1)N+M)$。$T=0$ を許す。

## なぜ正しいか

ちょうど時刻 $t$ に各都市へ入る最安値を保持する。道路の時間は正なので、すべての遷移はより後の時刻にのみ届く。出発都市自身の料金から始め、到着都市の料金を遷移ごとに足し、終点で時刻の上限までの最小値を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TimeBudgetedCityTolls.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(time_budgeted_city_tolls({4,2,7},{{0,1,2},{1,2,2},{0,2,8}},0,2,4)==13);
}
~~~
{% endraw %}
