---
title: 予約済みの乗降を担当する最少タクシー台数を求める
documentation_of: ../../daily/algorithm/TaxiFleetChains.hpp
---

## 問題

各予約の開始・終了時刻と乗降位置が与えられる。予約間をマンハッタン距離だけ空車走行するとき、全予約をこなす最少台数と各車の担当順を求める。

## API

`taxi_fleet_chains(rides)` は最少台数分の予約番号列を返す。

予約は正時間で、乗降点間を指定時間内に移動できること。初回は任意の場所から開始できる。前件の終了＋空車移動時間が次件開始と等しければ乗り継いでよい。

## 計算量

$N$ は予約数、$E$ は接続可能な順序対数。 時間 $O(N^2+E\sqrt N)$、領域 $O(N+E)$。

## なぜ正しいか

終了後、次の開始場所に間に合う予約対だけを辺にすると、予約時間が正なのでDAGになる。1車の仕事列がDAG上の1本の道になり、全予約をちょうど1度担当する最少台数は最小パス被覆に等しい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TaxiFleetChains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TaxiAppointment> jobs{ {0,2,0,0,1,0},{3,5,2,0,3,0}};
    auto s=taxi_fleet_chains(jobs);assert(s.size()==1 && s[0].size()==2);
}
~~~
{% endraw %}
