---
title: 終点への最短経路集合の選択で指定頂点被覆数を最大化
documentation_of: ../../daily/algorithm/ShortestCommutePassengerCoverage.hpp
---

## 問題

全員が一つの駅から出発する。各運転者が自宅への最短路を一本ずつ選び、その途中の駅に住む同乗者を最も多く送り届けるとき、残る人数を求める。

## API

`ShortestCommutePassengerCoverage::solve(n, edges, start, drivers, riders)`。`drivers` と `riders` は人ごとの居住駅番号、重複や出発駅と同じ居住駅も可。道路網は連結無向・単位長、`riders.size() <= 10`。出発駅に住む同乗者は送迎不要。

## 計算量

非自宅の同乗者数を $K$、運転者数を $F$ として時間 $O((N+M)2^K+F4^K)$、空間 $O(N2^K+M)$。

## なぜ正しいか

出発駅からの BFS 距離が一つ増える向きだけが最短路に使える。その DAG 上で一経路が通過した同乗者集合をビット集合として伝播する。各運転者は自宅で実現可能な集合の一つだけを選べるから、運転者を一人ずつ加え、送迎済み集合との和集合を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ShortestCommutePassengerCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{0,2},{1,3},{2,3}};
    assert(ShortestCommutePassengerCoverage::solve(4,e,0,std::vector<int>{3},std::vector<int>{1,2})==1);
}
~~~
{% endraw %}
