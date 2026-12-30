---
title: 全グラフ辺を長さ2の歩道に分割する構成
documentation_of: ../../daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp
---

## 問題

単純無向道路網のすべての道路を一度ずつ使い、各行程を異なる二辺からなる長さ二の道に分割する。可能なら全行程を返す。

## API

`PartitionRoadsIntoTwoHopTrips::split(n,roads)` は `optional<vector<Trip>>`。`Trip{start,middle,finish,left,right}` は三駅・入力の二辺番号（すべて 0 始まり）。入力は単純無向グラフで、非連結でもよい。

## 計算量

単純性の検査込みで時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

全域森を取り、非木辺を片端に預ける。森を下から処理し、駅に預かった辺をそこを中継する二辺路として組にする。余りが一辺あれば親辺と組み、なければ親辺だけを親に預ける。根に一辺が残る場合だけ成分辺数が奇数で不可能となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3},{3,4}};
    auto p=PartitionRoadsIntoTwoHopTrips::split(5,e);
    assert(p && p->size()==2);
}
~~~
{% endraw %}
