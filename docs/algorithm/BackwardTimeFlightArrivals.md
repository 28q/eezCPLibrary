---
title: 到着が出発より過去でもよい航空券の最早到着
documentation_of: ../../daily/algorithm/BackwardTimeFlightArrivals.hpp
---

## 問題

発着時刻つきの便と各駅の最短乗換時間が与えられる。到着時刻が出発より早い便も使えるとき、指定駅から各駅に到着可能な最も早い時刻を求める。

## API

`earliest(layover, flights, s, start)`。時刻は非負の `uint32_t`。`Flight{from, depart, to, arrive}` で `arrive < depart` も可。出発地点では開始時刻に整備待ちなしで乗れ、再訪後は通常の乗換時間を守る。

## 計算量

駅数 $N$、便数 $M$ として時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

一つの空港で早く準備できるほど使える出発便の集合が広がる。各駅の便を時刻順に整理し、新しく使えるようになった便だけを後ろから処理する。過去へ戻る便で準備時刻が改善したら、その空港を再びキューに入れる。各便は一度だけ調べられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BackwardTimeFlightArrivals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=BackwardTimeFlightArrivals;std::vector<std::uint32_t> lay{100,1,5};std::vector<P::Flight> f{{0,0,1,10},{1,11,1,0},{1,1,2,20}};
    auto a=P::earliest(lay,f,0,0);assert(a[1]==0 && a[2]==20);
}
~~~
{% endraw %}
