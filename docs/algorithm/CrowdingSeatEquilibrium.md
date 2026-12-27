---
title: 周囲の混み具合で一斉に着席・離席する座席盤を安定まで更新する
documentation_of: ../../daily/algorithm/CrowdingSeatEquilibrium.hpp
---

床・空席・使用中席からなる盤で、周囲8セルに誰もいない空席は埋まり、4席以上埋まった隣接席を持つ使用中席は空く。すべてを同時に更新し、指定回数以内の安定盤を調べる。

## API

`crowding_seat_equilibrium(board,limit)`。床 .、空席 L、使用中 # 。roundsは実際に盤が変化した回数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrowdingSeatEquilibrium.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=crowding_seat_equilibrium({"LL","LL"},5); assert(v.stable && v.occupied==4 && v.rounds==1);
}
~~~
{% endraw %}

## 正当性

各ラウンドの空席・使用席判定は直前の盤からだけ行い、別盤に書く。全席で前後が一致した場合に限って固定点と判定する。期限で打ち切る場合にも最後の盤でさらに変化可能かを一度調べる。

## 計算量・制約

初期化 $O(HW)$、1ラウンド $O(HW)$、空間 $O(HW)$。
