---
title: 航空券を使い切る辞書順最小の旅程
documentation_of: ../../daily/algorithm/FlightCouponItinerary.hpp
---

## 問題

出発都市と一度ずつ使う有向航空券の多重集合から、全券を使い切る都市列のうち辞書順最小のものを求める。

## API

`flight_coupon_itinerary(n,start,flights)` は都市列、不能なら `nullopt`を返す。

都市の大小は整数の通常順。同一券が複数あってよく、帰着先は任意。

## 計算量

N は都市数、M は券数。 時間 $O(N+M\log M)$、領域 $O(N+M)$。

## なぜ正しいか

出入次数を満たすとき、辞書順に辺を取り出す Hierholzer 法の帰りがけで逆順に確定する。残りを辿れない枝は帰りがけで末尾に回り、残りを完遂できる最小行先が先頭になる。未使用券が残れば不可能。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FlightCouponItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=flight_coupon_itinerary(3,0,std::vector<std::pair<int,int>>{ {0,1},{0,2},{2,0} }); assert(p && (*p)[1]==2);
}
~~~
{% endraw %}
