---
title: 有限枚のナイト移動券と四近傍歩行で最短距離を求める
documentation_of: ../../daily/algorithm/KnightPassGridRoute.hpp
---

壁を避けて上下左右に歩くほか、通過中の壁を飛び越すナイト移動を高々 K 回だけ使える。指定した二点間の最少手数を求める。

## API

`knight_pass_grid_route(walls,start,goal,k)`。1は壁。始点・終点は通行可能とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightPassGridRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(knight_pass_grid_route({"010","100"},{0,0},{1,2},1)==1);
}
~~~
{% endraw %}

## 正当性

マスと使用券枚数を状態とする。歩行遷移は枚数を保ち、跳躍は一枚消費する。全辺一手なので幅優先探索で最短手数が決まる。マスを再訪する最短路は閉路を除去でき、券をマス数より多く持つ必要はない。

## 計算量・制約

$S=HW,\ K\leftarrow\min(K,S-1)$ として時間・空間 $O(S(K+1))$。状態数は2,000万以下。
