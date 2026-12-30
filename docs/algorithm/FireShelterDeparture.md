---
title: 多点 BFS で定まる頂点到達期限付き格子経路の最大開始時刻
documentation_of: ../../daily/algorithm/FireShelterDeparture.hpp
---

障害物付き格子と複数の初期頂点、始点 $s$、終点 $t$ が与えられる。初期頂点集合からの4近傍最短距離 $d(v)$ を多点 BFS で求める（到達不能なら無限大）。$s$ から毎時刻1辺進む経路について、終点以外の各頂点（始点を含む） $v$ では到着時刻 $<d(v)$、終点では $\le d(t)$ を許すとき、始点で待てる最大時間を求める。

関連する一般版: [到達期限付き経路](EscapeBeforeSpread.hpp.html)。

## API

`fire_shelter_departure(board,start,shelter)`。. は通行可能、F は初期頂点、# は障害物。possible=trueでlatestが空なら無制限。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FireShelterDeparture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=fire_shelter_departure({"...","###","F##"},{0,0},{0,2}); assert(p.possible && !p.latest);
}
~~~
{% endraw %}

## 正当性

多点 BFS で各頂点の到達期限を求める。開始時刻を固定した実行可能性は期限を満たす頂点だけを通る BFS で判定でき、開始時刻について単調。頂点数以上待てる場合、経路の全頂点の期限は無限大。

## 計算量・制約

$S=HW$ として時間 $O(S\log(S+1))$、空間 $O(S)$。
