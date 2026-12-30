---
title: 一方の頂点集合だけを出口へ連結できる障害セル配置
documentation_of: ../../daily/algorithm/SelectiveExitBarriers.hpp
---

壁、空き床、良い駒 G と悪い駒 B の配置がある。空き床の一部を壁にしてすべての G を右下の出口に通し、どの B も出口に届かなくする配置を求める。

## API

`selective_exit_barriers(g)`。空きは `.`、壁は `#`。GとBは歩行を妨げない。空きの出口そのものを塞いでもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SelectiveExitBarriers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(selective_exit_barriers({"G..","..B","..."}).has_value()==false);
}
~~~
{% endraw %}

## 正当性

解で使用するGから出口までの経路はどれもBの隣のセルを通れない。通った場合はBもそこから出口に到達する。したがってBの周囲の空き床を全閉鎖しても既存解のGの経路を損なわない。Bの隣のGや出口上のBは到達条件を同時に満たせないため、最後に出口の成分を直接検証する。

## 計算量・制約

時間・領域 $O(HW)$。
