---
title: 往復を通して一度だけ使える給油券で最小費用の往復を作る
documentation_of: ../../daily/algorithm/SingleUseRoundtripFuel.hpp
---

## 問題

容量Hで一直線上の終点へ往復し、途中の各スタンドで一度しか買えない燃料パックを適切な方向で購入する最小費用。

## API

`single_use_roundtrip_fuel(h, target, stations, max_cells=1000000)`。`FuelPackStop{position,price,liters}` は座標順で、すべて $0<x<target$。タンクは初め満タン、給油後は容量で切り詰める。容量は非負整数。片側 DP 表が `max_cells` を超えれば `length_error`。

## 計算量

$N$ スタンドに対し時間 $O((N+1)(H+1)^2)$、空間 $O((H+1)^2+N)$。スタンドや容量 0 を許す。

## なぜ正しいか

折り返し地点では行き・帰りの燃料が同じで費用 0。そこから外側へ区間を一つずつ伸ばす。外側の出発残量を固定すると、内側駅に着いた時の残量は距離を引いた値。内側駅で買わない・往路で買う・復路で買うの三つを別々に選び、既知の内側往復表から帰路をつなぐ。この三択がスタンド一回制約を漏れなく重複なく表す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleUseRoundtripFuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(single_use_roundtrip_fuel(6,4,{{2,5,2}})==5);
    assert(!single_use_roundtrip_fuel(5,4,{}));
}
~~~
{% endraw %}
