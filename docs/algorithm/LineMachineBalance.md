---
title: 洗濯機が1回ずつ隣に渡して在庫を均等化する
documentation_of: ../../daily/algorithm/LineMachineBalance.hpp
---

## 問題

道上の各機械の在庫が与えられる。各ラウンド、各機械は開始時の在庫から高々1個をどちらかの隣へ渡せる。全機械を同数にする最少ラウンド数を求める。

## API

`line_machine_balance(stock)` は最少ラウンド数、均等化できなければ不可能を返す。

stock は uint32_t 列。空列は0。合計が台数で割り切れなければ nullopt。目標が一様であることが重要で、任意の目標配置にこの式を流用できない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(1)$。

## なぜ正しいか

目標平均からの過不足を d、境界を横切る正味流量を d の接頭辞和とする。片方の境界を流れる量の絶対値と、両側へ送る頂点の送出合計が下界になる。平均が正なら各機械には目標分の在庫がある。流量の向きに必要回数だけ上流と同時に中継できるため、直進区間の流量と分岐点の送出合計の最大がちょうど完了時間となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineMachineBalance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{1,0,5};
    assert(line_machine_balance(p)==3);
}
~~~
{% endraw %}
