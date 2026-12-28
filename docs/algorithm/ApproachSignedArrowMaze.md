---
title: 進入方向別の矢印に従う交差点迷路の最短経路を復元する
documentation_of: ../../daily/algorithm/ApproachSignedArrowMaze.hpp
---

各交差点には進入方位ごとに左折・直進・右折の許可集合がある。入口で指定された方位へ必ず一歩進んでから、出口に到達する最短交差点列を求める。

## API

`approach_signed_arrow_maze(signs,start,heading,goal)`。方位0,1,2,3=北東南西。マスク1,2,4=左直右。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ApproachSignedArrowMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<ArrowSigns>>a(1,std::vector<ArrowSigns>(2));assert(approach_signed_arrow_maze(a,{0,0},1,{0,1})->size()==2);
}
~~~
{% endraw %}

## 正当性

入口からの最初の一歩を別にする。以後は交差点と到着方位で次の候補が確定し、一歩の費用が一定なのでこの4層のグラフを幅優先探索して親を逆にたどる。

## 計算量・制約

時間・空間 $O(HW)$。
