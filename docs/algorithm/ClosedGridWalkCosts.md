---
title: 重み付き格子の各セルへちょうどK歩で戻る最小移動費
documentation_of: ../../daily/algorithm/ClosedGridWalkCosts.hpp
---

上下左右の辺に非負の対称コストを与える。同じ辺を繰り返し使えて、各出発セルへちょうど K 歩で戻る最少費用を、全出発セルについて求める。

## API

`closed_grid_walk_costs(h,w,right,down,k)`。right は H 行 W−1 列、down は H−1 行 W 列。K=0 なら全費用0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClosedGridWalkCosts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=closed_grid_walk_costs(1,3,{{4,7}},{},2);
    assert((v[0]==std::vector<std::int64_t>{8,8,14}));
}
~~~
{% endraw %}

## 正当性

奇数歩閉路は市松二部性から不可能。偶数歩では、往路・復路の安い方を折り返すと元の費用以下になる。従って K/2 歩の最小費用の2倍が必要十分で、終点自由の格子DPで全始点を一括計算できる。

## 計算量・制約

時間 $O(HW(K+1))$、領域 $O(HW)$。辺重みは非負の32bit整数。
