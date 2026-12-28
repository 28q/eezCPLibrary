---
title: 円の内側に等円の環を作ったときの半径と中心側・外側のすき間面積を求める
documentation_of: ../../daily/algorithm/TangentCircleRingGaps.hpp
---

半径Rの円に、隣同士が接し外周にも内接する同じ円を等間隔にN個配置する。小円の半径、小円に囲まれた部分と外周側に残る部分の面積を求める。

## API

`tangent_circle_ring_gaps(radius,n)`。N=1では同じ円を置く。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TangentCircleRingGaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=tangent_circle_ring_gaps(10,2);assert(z.radius==5&&z.center_area==0);
}
~~~
{% endraw %}

## 正当性

中心を結ぶ正N角形の半辺は(R−r) sin(π/N)=r。正多角形の面積からその内部にあるN個の扇形を引くと中央のすき間。全円から小円と中央の面積を引くと外側。

## 計算量・制約

時間・空間 $O(1)$。浮動小数近似。
