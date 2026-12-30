---
title: 一次元点の容量付き割当による絶対差和最小化
documentation_of: ../../daily/algorithm/LineRepairDepots.hpp
---

## 問題

数直線上のロボットと受入台数に上限がある工場が与えられる。全台を工場へ割り当てたときの総移動距離の最小値を求める。

## API

`line_repair_depots(robots,factories)` は最小総移動距離（定員が足りなければ不可能）を返す。

座標は int32_t。各工場は (位置, 非負の定員)。返り値は optional<int64_t>。重複位置、定員0、ロボット0台に対応する。手順は返さない。

## 計算量

$N$ はロボットの台数、$F$ は工場数。 時間 $O(N\log N+F\log F+NF)$、補助領域 $O(N+F)$。

## なぜ正しいか

数直線上の交差する2組は行先を交換しても総距離が増えない。位置順の各工場へ連続した範囲を渡すDPを作り、その工場までの距離の累積和で遷移の差分を分離する。定員幅の滑る最小値を単調キューで更新する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineRepairDepots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> robots{0,4,6};
    auto d=line_repair_depots(robots,{{2,2},{6,2}});
    assert(d && *d==4);
}
~~~
{% endraw %}
