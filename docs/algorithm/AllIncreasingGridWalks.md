---
title: 4近傍を狭義増加で進む任意始終点の全経路数
documentation_of: ../../daily/algorithm/AllIncreasingGridWalks.hpp
---

整数盤から任意のセルで始まり、上下左右に隣接するより大きな値のセルへ何度でも進む。出発から終了までの全セル列の個数を、1セルのみの列も含め指定法で求める。

## API

`all_increasing_grid_walks(a,mod)`。法は1以上の32bit整数で合成数も可。同値セル間の移動は不可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AllIncreasingGridWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=all_increasing_grid_walks({{1,2},{2,3}},100);
    assert(v.total==10 && v.ending[1][1]==5);
}
~~~
{% endraw %}

## 正当性

値が増える向きの辺は閉路を持たない。値順に処理し、各セルで終わる数を1セル経路と全ての小さい隣接セルからの経路数の和とする。終点で排他的に分けられるので全セルについて足せばよい。

## 計算量・制約

$S=HW$、時間 $O(S\log S)$、領域 $O(S)$。
