---
title: 障害物付き格子の対角直進最短回数と最短着地点列数
documentation_of: ../../daily/algorithm/ObstacleBishopRoute.hpp
---

斜め四方向に壁の直前までの任意の正の距離だけ滑れる。二点の間の最少移動回数と、最短の着地点列の個数を求める。

## API

`obstacle_bishop_route(board,start,goal,mod=1000000007)`（名前空間 `eez::daily::board`）

`#` が壁、`.` が床。始点・終点は床。`nullopt` は到達不能。`moves`, `ways`（正の法における剰余）, `stops`（両端を含む一例）を持つ。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ObstacleBishopRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=obstacle_bishop_route({"...","...","..."},{0,0},{0,2}); assert(r && r->moves==2 && r->ways==1);
}
~~~
{% endraw %}

## 判定の根拠

斜めの連続床列ごとに最初に触れるBFS層の全通り数を集計し、次層へ一度だけ配る。二点を含む対角線は高々一本で二重計数しない。同じ対角線内で二回続けて移動する経路は最短ではない。

## 計算量と契約

前処理・探索・領域は $O(HW)$。数え上げの法が1でも経路復元は可能。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
