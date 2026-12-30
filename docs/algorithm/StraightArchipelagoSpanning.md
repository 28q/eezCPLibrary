---
title: 四連結成分間の長さ2以上の直線辺による最小全域木
documentation_of: ../../daily/algorithm/StraightArchipelagoSpanning.hpp
---

陸の四連結成分を島とする。橋は同じ行か列の二島間の海だけをまっすぐ通り、少なくとも2マスの海を渡る。交差地点で乗り換えない条件で全島を結ぶ橋の最少総長と実際の橋を求める。

## API

`straight_archipelago_spanning(land)`。海だけなら空の計画。交差する橋があっても互いに干渉しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StraightArchipelagoSpanning.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=straight_archipelago_spanning({"1001"}); assert(v && v->length==2 && v->bridges.size()==1);
}
~~~
{% endraw %}

## 正当性

島をラベル付けして各行・列の連続した海区間を走査する。有効な直線橋は両端に異なる島がある長さ2以上の区間と一致する。この多重グラフの最小全域木が最小橋長を与える。

## 計算量・制約

$S=HW$、候補橋数 $B$ として時間 $O(S+B\log(B+1))$、空間 $O(S+B)$。
