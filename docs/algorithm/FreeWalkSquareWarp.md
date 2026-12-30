---
title: 四近傍費用 0・周囲 5×5 への移動費用 1 の格子最短路
documentation_of: ../../daily/algorithm/FreeWalkSquareWarp.hpp
---

壁付き格子の床で四近傍は無料、縦横の座標差がともに2以内の任意の床へは壁を飛び越えて1回でワープできる。終点までの最小ワープ回数を求める。

## API

`free_walk_square_warp(g,start,goal)`。床 `.`、壁 `#`、両端は床。経路の歩数ではなくワープ回数だけを最小化。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FreeWalkSquareWarp.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(free_walk_square_warp({".#.#."},{0,0},{0,4})==2);
}
~~~
{% endraw %}

## 正当性

通常移動とワープを0辺と1辺に対応させる。0-1 BFSは現在の最小距離の次として距離の同じ候補を先頭に、1大きい候補を末尾に置くので、確定距離が単調になる。

## 計算量・制約

時間・領域 $O(HW)$。1セルからの移動候補は定数個。
