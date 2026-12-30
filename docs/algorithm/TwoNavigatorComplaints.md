---
title: 二つの辺費用体系の最短路からの逸脱数合計の最短路
documentation_of: ../../daily/algorithm/TwoNavigatorComplaints.hpp
---

## 問題

各有向辺には二種類の費用がある。それぞれの費用で見て、現在の頂点から終点への最短路に含まれない辺を選ぶと逸脱数を 1 増やす。 二体系の逸脱数合計の最小値を求める。

## API

`two_navigator_complaints(n,roads,s,t)` は警告数、到達不能は −1。`NavigatorRoad{u,v,a,b}` は有向で、各費用は正の32ビット値。最短路が複数あるとき、そのいずれかに続ける辺なら警告なし。

## 計算量

$O(N+M\log M)$ 時間、$O(N+M)$ 領域。

## なぜ正しいか

各案内別に終点から逆グラフで最短距離を求める。$u\to v$ がその案内で採用可能なのは $d(u)=w(u,v)+d(v)$ の時に限る。各辺の違反数は0・1・2の静的重みになり、残りは前向き最短路でよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoNavigatorComplaints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<NavigatorRoad> r{{0,1,2,5},{0,2,3,1},{2,1,1,1}};
    assert(two_navigator_complaints(3,r,0,1)==1);
}
~~~
{% endraw %}
