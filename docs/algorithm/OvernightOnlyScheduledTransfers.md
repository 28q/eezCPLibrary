---
title: 夜間のみの周期時刻付き辺を通る最少周期跨ぎ数
documentation_of: ../../daily/algorithm/OvernightOnlyScheduledTransfers.hpp
---

## 問題

毎日繰り返す時刻表で、夕方から翌朝までに完結する便だけを利用する。指定駅間を結ぶとき、駅で昼間を越して次の夜を待つ回数の最小値を求める。

## API

`OvernightOnlyScheduledTransfers::minimum(n,trips,s,t)`。`Trip{u,v,departure,duration}` は毎日の有向便で、時刻は整数時（0..24）、所要は正。18 時から翌 6 時までに乗降できる便のみ使用し、最初の日の 18 時から駅にいる。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。一日を固定の 24 時間として扱う。

## なぜ正しいか

夜の開始を位相 0、翌朝を位相 12 に置く。夜間に完結する便だけを残し、駅・到着位相を状態とする。便の出発位相を過ぎていれば次夜まで 1 回待ち、それ以外は同じ夜に乗れる。各駅で（待った回数、到着位相）の辞書順最小だけを残す。早い到着は待つことで遅い到着を再現できるため、優先度付き探索で終点の最小待機回数が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OvernightOnlyScheduledTransfers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=OvernightOnlyScheduledTransfers;
    std::vector<A::Trip> e{{0,1,22,3},{1,2,23,2}};
    assert(A::minimum(3,e,0,2)==1);
}
~~~
{% endraw %}
