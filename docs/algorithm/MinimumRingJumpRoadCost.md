---
title: 環状路線の固定幅接続で全駅を結ぶ最小費用
documentation_of: ../../daily/algorithm/MinimumRingJumpRoadCost.hpp
---

## 問題

N 駅の環で、指定された歩幅の二駅間に指定単価で線路を敷ける。全駅を結ぶ最小費用と歩幅別の購入本数を求める。

## API

`minimum_ring_jump_road_cost(n, options)`。`options` は `(歩幅, 単価)` の符号なし 32 ビット整数対。駅数は正、歩幅は環上で折り返す。

## 計算量

種類数 $M$ に対し、時間 $O(M\log M+M\log N)$、空間 $O(M)$。

## なぜ正しいか

使用済み歩幅で移動できる差は、環長とそれらの歩幅の最大公約数 $g$ の倍数。成分数は $g$ で、次の歩幅 $a$ により $\gcd(g,a)$ まで減る。この差だけの辺を安い単価順に取り込むのは展開後の Kruskal と同じである。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumRingJumpRoadCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=minimum_ring_jump_road_cost(6,{{2,1},{3,4}});
    assert(z && z->cost==8 && z->counts[0]==4);
}
~~~
{% endraw %}
