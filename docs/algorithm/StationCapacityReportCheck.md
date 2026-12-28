---
title: 乗降人数と乗り残しの駅別記録から、最初に矛盾する駅を求める
documentation_of: ../../daily/algorithm/StationCapacityReportCheck.hpp
---

定員一定、初終点は空車とする。駅ごとの降車・乗車・待機の順に記録が与えられる。満員以外の待機と終点の待機は禁止する。 全駅の記録が有効なら空、それ以外は最初の矛盾駅を返す。

## API

`station_capacity_report_check(cap,reports)`。要素は{降車,乗車,待機}で非負64ビット。

~~~cpp
#include "daily/algorithm/StationCapacityReportCheck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint64_t,3>>r{ {0,2,1},{2,0,0} };assert(!station_capacity_report_check(2,r));
}
~~~

## 正当性と計算量

降車は現乗車数以下、乗車は降車後の空席以下でなければならない。待機と空席が両立しないこと、終点で待機・乗客が残らないことを確かめれば各記録を順に再現できる。

駅数 $N$ に対して時間 $O(N)$、空間 $O(1)$。
