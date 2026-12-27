---
title: 出口までの最小歩数を保ったまま拾える報酬を最大化する
documentation_of: ../../daily/algorithm/ShortestMazeLoot.hpp
---

障害物と非負報酬の迷路、入口と出口に対し、上下左右に移動する最小歩数と、それを満たす経路中の報酬和の最大値を求める。

## API

`shortest_maze_loot(matrix,start,goal)`。−1は壁。入口・出口の報酬を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ShortestMazeLoot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=shortest_maze_loot({{1,4},{2,1}},{0,0},{1,1}); assert(p && p->steps==2 && p->reward==6);
}
~~~
{% endraw %}

## 正当性

BFSで距離層を順に確定する。最短路の各辺では距離が1だけ増すため、次層への辺ごとに報酬和の最大値と親を更新する。最短路で同じマスを再訪しないことから各報酬は一度だけ加わる。

## 計算量・制約

時間・空間ともに $O(HW)$。
