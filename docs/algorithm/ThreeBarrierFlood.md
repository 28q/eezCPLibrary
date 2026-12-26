---
title: 3個の壁で格子の水の広がりを遮り残る空地を最大化する
documentation_of: ../../daily/algorithm/ThreeBarrierFlood.hpp
---

8×8以下の盤に壁・空地・水源を与える。空地をちょうど3個壁に変えた後、水が辺を共有する全空地へ広がる。濡れずに残る空地数を最大化する。

## API

`three_barrier_flood(a)`。0=空、1=壁、2=水源。壁にできる空地が3未満なら空。水が来なくても3壁は必須。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeBarrierFlood.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=three_barrier_flood({{2,0,0,0,0}});
    assert(b && b->dry==1);
}
~~~
{% endraw %}

## 正当性

空地から3個の非順序組を列挙し、壁にした経路を完全に除いて全水源から到達可能なセルを求める。固定盤の各列端をマスクして64bitのシフトで4近傍を同時展開する。到達できない残りの空地数を最大化すればよい。

## 計算量・制約

空地 $E$、盤面 $S=HW\le64$ として時間 $O(S+\binom E3 S)$、補助領域 $O(E)$。
