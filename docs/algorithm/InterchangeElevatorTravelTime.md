---
title: 異なる階に止まるエレベーター間の乗換時間を含む最速移動
documentation_of: ../../daily/algorithm/InterchangeElevatorTravelTime.hpp
---

## 問題

各エレベーターの停止階と一階当たりの時間が与えられる。同じ階で別のエレベーターに乗り換える固定時間を含め、指定階間の最少移動時間を求める。

## API

`InterchangeElevatorTravelTime::minimum(lifts,from,to,transfer)`。`Lift{seconds_per_floor,stops}` は 16 bit の非負の階数・秒数。乗換時間は `uint32_t`。停止階の順序・重複は不問。最初の乗車は無料。

## 計算量

停止階の延べ個数を $S$、機数を $L$ として時間 $O((S+L)\log(S+L))$、空間 $O(S+L)$。

## なぜ正しいか

各停止位置に「その機に乗った状態」を置き、同じ機の隣り合う停止階を実時間で結ぶ。階ごとに共通の乗換点を置き、下車無料・再乗車有料で接続する。出発階の全乗車状態から一斉に探索すれば、初乗り分は課金されない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InterchangeElevatorTravelTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using L=InterchangeElevatorTravelTime;
    std::vector<L::Lift> lifts{{2,{0,5}},{1,{5,12}}};
    assert(L::minimum(lifts,0,12,10)==27);
}
~~~
{% endraw %}
