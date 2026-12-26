---
title: 片道便の一枚だけを半額にして最少費用で到着する
documentation_of: ../../daily/algorithm/HalfPriceFlightTicket.hpp
---

## 問題

非負整数運賃の有向便で、一便の運賃だけを半額切り捨てにできる。割引対象と最安費用を求める。

## API

`half_price_flight(n,flights,s,t)`。`DiscountFlight{from,to,price}` は非負整数。割引はちょうど一回使い、奇数料金は切り捨て。帰るループを含め利用できる辺がなければ `nullopt`。同費用は割引便の最小 ID。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

ある便を選んで割引すると、前後には通常料金の最短旅程を独立に使える。始点からの距離と終点へ向かう逆グラフ上の距離を一度ずつ計算し、各便の半額と足し合わせる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HalfPriceFlightTicket.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<DiscountFlight> e{{0,1,10},{1,2,3},{0,2,17}};
    auto p=half_price_flight(3,e,0,2);assert(p && p->first==8 && p->second==0);
}
~~~
{% endraw %}
