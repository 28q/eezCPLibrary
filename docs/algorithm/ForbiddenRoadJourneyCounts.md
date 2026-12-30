---
title: 自己ループ・指定辺を除いた完全グラフの K 歩の歩道数
documentation_of: ../../daily/algorithm/ForbiddenRoadJourneyCounts.hpp
---

## 問題

完全無向グラフから指定辺と自己ループを除いた駅網が与えられる。始点からちょうど $K$ 回移動する旅程数を各終点について求める。

## API

`solve(n, roads, source, k, mod)` は全終点の個数を返す。`roads` は通行不可の辺（0 始まり、重複・ループなし）。`mod > 0`、既定値は $998244353$。

## 計算量

時間 $O(N+M\log M+K(N+M))$、空間 $O(N+M)$（ここで $M$ は禁止辺数）。

## なぜ正しいか

各ステップで直前の全終点の旅程数を合計する。次の駅 $v$ にはこの全体から、自己ループ分と $v$ への禁止辺を使う分を引けばよく、道が多数ある完全グラフ本体を組み立てる必要がない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForbiddenRoadJourneyCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=ForbiddenRoadJourneyCounts; std::vector<P::Edge> no{{0,1}};
    auto a=P::solve(3,no,0,2); assert(a[0]==1 && a[1]==1 && a[2]==0);
}
~~~
{% endraw %}
