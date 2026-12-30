---
title: 入次数と出次数が一致する頂点を最大化する辺向き付け
documentation_of: ../../daily/algorithm/MostBalancedOneWayStations.hpp
---

## 問題

無向道路すべてに一方向を割り当て、入次数と出次数が等しい駅を最多にする向きの一例を求める。

## API

`MostBalancedOneWayStations::solve(n, edges)` は `Result{count, oriented}` を返す。孤立駅も入次数＝出次数に含め、多重辺・自己辺・非連結を許す。駅は 0 始まり。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

次数が奇数の駅は平衡不能。各奇数駅と仮想駅を結べば全頂点の次数が偶数になる。未使用辺で閉じた歩道をたどり向き付ければ各閉路で入出が等しくなり、仮想辺を消しても元の偶数駅は平衡のまま。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MostBalancedOneWayStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    auto r=MostBalancedOneWayStations::solve(4,e);
    assert(r.count==2 && r.oriented.size()==2);
}
~~~
{% endraw %}
