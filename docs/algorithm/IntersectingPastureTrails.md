---
title: 東進と北進の草原歩行者がいつ止まり誰を間接的に止めるか
documentation_of: ../../daily/algorithm/IntersectingPastureTrails.hpp
---

## 問題

各歩行者が東または北に直進し、別の人が早く通った地点で停止する。停止時刻・きっかけの歩行者と連鎖人数を求める。

## API

`intersecting_pasture_trails(walkers)`。`PastureWalker{x,y,direction}` は `int32_t` の座標と `'N'/'E'`。全員の $x$ は相異なり、$y$ も相異なる必要がある。`TrailStops{time,parent,affected}` の停止時刻は無限なら `nullopt`、直接の原因がなければ `parent=-1`。

## 計算量

東・北の交差候補数を $C$ として時間 $O(N^2+C\log C)$、空間 $O(N+C)$。

## なぜ正しいか

直交する二人の交点を、遅い側が到着する予定時刻で処理する。早い側が交点まで走り、遅い側がまだ停止していなければ足跡が残っているため遅い側が止まる。同時到着では止まらない。原因側の出発座標和 $x+y$ は相手より必ず大きいので、小さい順に停止連鎖の人数を足せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntersectingPastureTrails.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<PastureWalker> w{{0,2,'E'},{4,0,'N'}};auto a=intersecting_pasture_trails(w);
    assert(a.time[0]==4 && a.parent[0]==1 && a.affected[1]==1);
}
~~~
{% endraw %}
