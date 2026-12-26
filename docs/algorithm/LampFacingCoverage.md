---
title: 最大8灯の直線照明の向きを選び暗いセルを最小にする
documentation_of: ../../daily/algorithm/LampFacingCoverage.hpp
---

8×8以下の壁付き盤に、単方向・対向・直角・三方向・四方向の直線ランプを最大8個置く。各ランプを90度単位で回転し、どの光も当たらない空きセルを最小にする。

## API

`lamp_facing_coverage(a)`。0=空き、1..5=上述の型、6=壁。向き0は順に上・上下・上右・上右下・全方向。ランプ同士は光を遮らない。回転は時計回り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LampFacingCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=lamp_facing_coverage({{0,1,0}});
    assert(a.unlit==1 && a.rotations.size()==1);
}
~~~
{% endraw %}

## 正当性

各灯の各向きについて、壁で止まる光線上の空きセルを64bitの集合にする。全ての向きの組について集合和の大きさを取り、最大のものを保持すれば最適。

## 計算量・制約

$C\le8$ 灯、$H,W\le8$ とし、時間 $O(HW+C(H+W)+4^C)$、領域 $O(C+HW)$。
