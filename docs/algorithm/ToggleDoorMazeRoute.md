---
title: 指定セルで状態ビットを反転する二種類の通過条件付き格子最短路
documentation_of: ../../daily/algorithm/ToggleDoorMazeRoute.hpp
---

壁、状態ビットが 0 または 1 の場合だけ通過可能な二種類のセル、状態ビットを反転するセルからなる格子で、始点から終点への最小移動辺数を求める。

## API

`toggle_door_maze_route(board)`。S・Gは各1個、床. 壁#、初期開扉o、閉扉x、スイッチ?。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ToggleDoorMazeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(toggle_door_maze_route({"S?xG"})==3);
}
~~~
{% endraw %}

## 正当性

現在位置と反転回数の偶奇を状態とする。一歩の全遷移は現状態で扉を検査し、移動先がスイッチなら偶奇を変えれば表せる。全辺長1なのでBFSが最短を与える。

## 計算量・制約

時間・空間 $O(HW)$。
