---
title: 旅程の最重辺を無料・最軽辺を倍額にして最安値を求める
documentation_of: ../../daily/algorithm/ExtremeRoadWeightAdjustments.hpp
---

## 問題

旅程の辺重み合計から最大重みを引き最小重みを足した値が最小となる、各都市への歩道費用を返す。

## API

`extreme_road_weight_adjustments(n, edges, s)`。`ExtremeFareRoad{a,b,weight}` は無向、非負の `uint32_t`。各都市について `optional<uint64_t>` を返す。始点自身は空の旅程の 0 も選べる。

## 計算量

$N$ 地点、$M$ 道路で時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

固定した歩道では、任意の一回を無料にして別の一回を倍額にする（同じ通過に両方適用可）最良の選び方は、最大重みを引き、最小重みを足すもの。無料・倍額を使ったかの二ビットと都市で状態を作れば、各遷移は 0、元の重み、その二倍のどれかで全て非負。両方を使い切った最短距離が答えである。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExtremeRoadWeightAdjustments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=extreme_road_weight_adjustments(3,{{0,1,2},{1,2,8}},0);
    assert(r[0]==0 && r[1]==2 && r[2]==4);
}
~~~
{% endraw %}
