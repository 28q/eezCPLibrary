---
title: 普通路線と一回限りの特急券で最短行程を復元
documentation_of: ../../daily/algorithm/OneExpressTicketRoute.hpp
---

## 問題

普通の無向路線と、一回だけ利用できる別の特急路線群が与えられる。最速行程と、乗ったなら特急の乗車駅を求める。

## API

`shortest(n, common, express, s, t)`。両路線群の `Edge{u,v,time}` は双方向、非負整数。到着不能は `nullopt`。`Result{time,stations,ticket,board}` の後ろ二つは使用した特急の入力番号と乗車駅（未使用は −1）。同着は普通路線のみを優先する。

## 計算量

普通辺 $M$、特急辺 $K$ に対し時間 $O((N+M)\log(N+M)+K)$、空間 $O(N+M)$（出力を含む）。

## なぜ正しいか

特急を使う行程は、その前後の普通路線の部分と一本の特急で構成される。始点・終点からの普通路線最短距離で、各特急を両向きに試し、普通路線だけの候補と比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneExpressTicketRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OneExpressTicketRoute;
    auto r=P::shortest(3,{{0,1,8},{1,2,8}},{{0,2,3}},0,2);
    assert(r && r->time==3 && r->board==0 && r->stations.size()==2);
}
~~~
{% endraw %}
