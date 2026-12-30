---
title: 東向き・南向きの二段階同時移動トーラス格子の停止時刻
documentation_of: ../../daily/algorithm/TwoPhaseTorusTraffic.hpp
---

環状の長方形で、各tickに東行群が移動開始時に空いていた隣セルへ一斉に一歩進み、その後南行群が同じ規則で進む。期限内に全員が動かない初回tickを求める。

## API

`two_phase_torus_traffic(board,limit)`。空所 .、東 >、南 v。limit=0では未試行。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoPhaseTorusTraffic.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=two_phase_torus_traffic({">v","vv"},5); assert(v.stationary_tick==1);
}
~~~
{% endraw %}

## 正当性

各群の移動はその群の開始前状態を読む。全員同方向のため異なる移動元から同じ行先は生じず、別盤への更新は一斉移動と同じ。東群を反映した状態から南群を処理する。

## 計算量・制約

初期化 $O(HW)$、1ラウンド $O(HW)$、空間 $O(HW)$。
