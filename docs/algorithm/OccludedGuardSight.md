---
title: 遮蔽物・他の番人で止まる四方の視線から死角を求める
documentation_of: ../../daily/algorithm/OccludedGuardSight.hpp
---

空きセル、壁、番人を配置した格子を与える。各番人は上下左右を見渡すが、壁か別の番人で停止する。どの方向からも見えない空きセルを数え、各セルの被視方向も返す。

## API

`occluded_guard_sight(grid)`。.は空、#は壁、Gは番人。方向ビットは視線の進行方向を北東南西0..3で表す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OccludedGuardSight.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("G.#."); auto z=occluded_guard_sight(b); assert(z.blind==1 && z.directions[0][1]==2);
}
~~~
{% endraw %}

## 正当性

各行・列を正順と逆順で走査し、直近の遮蔽物が番人であれば、次の空セルはその方向から見られる。壁はフラグを消し、番人はフラグを立てる。

## 計算量・制約

時間・空間 $O(HW)$。
