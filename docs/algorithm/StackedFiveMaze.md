---
title: 5層を並べ替え・回転して立方迷路の対角間距離を最小化する
documentation_of: ../../daily/algorithm/StackedFiveMaze.hpp
---

5枚の5×5の通行盤を、各々90度単位で回し任意の順に積み重ねる。6方向移動で最下層左上から最上層右下に達する最短距離と、実現する組み方を求める。

## API

`stacked_five_maze(layers)`。1が通路。層は5枚固定。辺方向にのみ移れる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedFiveMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Bits> g(5,Bits(5,std::string(5,'1')));
    assert(stacked_five_maze(g)->distance==12);
}
~~~
{% endraw %}

## 正当性

各層4姿勢の25bit通路マスクを先に作る。順列×姿勢を列挙し、連続する層間に共通通路がない枝を省く。完成配置は6近傍BFSで評価する。マンハッタン距離12に達したらこれ以上は短くできない。

## 計算量・制約

5層固定。最悪で $5!4^5$ 通りに対し125セルの BFS、領域は125セルに比例する。
