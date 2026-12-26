---
title: 各列を単色にし隣り合う列を異色にする最少数字変更
documentation_of: ../../daily/algorithm/DistinctNeighborDigitColumns.hpp
---

0..9の数字盤からセルの値を個別に変え、各列内が全て同じで、隣接する列の値が異なるようにする。最少変更数と採用する各列の数字を求める。

## API

`distinct_neighbor_digit_columns(a)`。空盤なら変更0、列列は空。縦方向が同値、横方向だけ異値。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctNeighborDigitColumns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=distinct_neighbor_digit_columns({{1,2,2},{1,2,3}});
    assert(v.changes==1);
}
~~~
{% endraw %}

## 正当性

列 c を数字 d にすると、必要変更数は高さから元々 d のセル数を引いた値で確定する。直前列の数字が d ではない各最適状態を比べ、選んだ遷移を逆に辿れば達成する列色が得られる。

## 計算量・制約

時間 $O(HW+10^2W)$、領域 $O(10W)$。
