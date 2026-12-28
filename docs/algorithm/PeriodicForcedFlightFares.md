---
title: 曜日ごとに変わる運賃で毎日違う都市へ渡る最安額
documentation_of: ../../daily/algorithm/PeriodicForcedFlightFares.hpp
---

## 問題

有向路線ごとに運賃と運休日の周期がある。指定した日数の間、毎日一便で他の都市へ移動し、最終日に目的都市へ着く最少旅費を求める。

## API

`minimum(n, arcs, s, t, days)`。`Arc{from,to,fare}` の `fare[0]` は初日の運賃、0 は欠航。都市は 0 始まり、自己便不可。到達不能は `nullopt`。0 日なら出発地にのみ無料で到着する。

## 計算量

都市数 $N$、便数 $M$、日数 $D$ に対し時間 $O(D(N+M)+M)$、補助空間 $O(N)$。

## なぜ正しいか

日ごとの最少額を都市別に保持する。次の日に運航される便だけを使い、前日の出発都市から最少額を更新する。表を新しくするので、暗黙の待機は起こらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicForcedFlightFares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F = PeriodicForcedFlightFares;
    std::vector<F::Arc> a{{0,1,{9,0}},{1,2,{0,2}}};
    assert(F::minimum(3,a,0,2,2) == 11);
}
~~~
{% endraw %}
