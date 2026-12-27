---
title: 回頭・前進に別コストを持つ迷路の全最適経路の通過域を求める
documentation_of: ../../daily/algorithm/TurningCostMazeCorridor.hpp
---

壁迷路で開始方向を指定し、左右90度回転または前方一歩という操作でゴールへ進む。費用最小値と、いずれかの最適経路が訪れるセルの集合を求める。

## API

`turning_cost_maze_corridor(board,s,t,heading=1,turn=1000,step=1)`。方向は上・右・下・左。費用は正のint。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TurningCostMazeCorridor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=turning_cost_maze_corridor({"..",".."}, {0,0},{1,1}); assert(v && v->cost==1002 && v->cells[1]=="01");
}
~~~
{% endraw %}

## 正当性

位置・向き状態で始点からとゴール全向きへの逆辺上からそれぞれDijkstraを行う。二距離の和が最小総費用に等しい状態だけが、最適な前後の経路をつなげる状態である。正費用なので連結した道は最適経路となる。

## 計算量・制約

時間 $O(HW\log(HW+2))$、空間 $O(HW)$。
