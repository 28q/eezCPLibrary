---
title: 壁を避け指定された順でチェックポイントをたどる
documentation_of: ../../daily/algorithm/OrderedMazeCheckpoints.hpp
---

壁付き格子と地点列に対し、先頭から出発して各地点に指定順に立ち寄る最小歩数と一つの経路を求める。後の地点を早く通過しても、その時点では訪問扱いしない。

## API

`ordered_maze_checkpoints(wall,points)`。1は壁。空の列や同地点の連続にも対応。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedMazeCheckpoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=ordered_maze_checkpoints({"00","00"},{{0,0},{1,1},{0,1}}); assert(p && p->steps==3);
}
~~~
{% endraw %}

## 正当性

各チェックポイントを必ず通り、そのたびに次区間の始点が確定する。各区間を独立に最短にしても他の区間の条件は変わらないので、BFS木の経路を連結すればよい。

## 計算量・制約

地点数を $K$、出力長を $L$ とすると時間 $O((K+1)HW+L)$、空間 $O(HW+L)$。
