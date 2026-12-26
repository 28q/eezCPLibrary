---
title: 空港・港を任意に併用して全都市をつなぐ最少建設費
documentation_of: ../../daily/algorithm/OptionalAirportPortNetwork.hpp
---

## 問題

個別の橋に加え、各都市に空港・港を各々設置できる。同種設備を置いた都市同士はすべて直結する。全都市の最少建設費を求める。

## API

`optional_terminal_network(air,sea,bridges)`。都市ごとの空港・港価格と任意の無向 `FacilityBridge{u,v,cost}` を渡す。同種設備どうしは追加料金なしでつながる。価格は `uint32_t`。空の都市集合または単独都市では 0。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$（設備種は 2 に固定）。

## なぜ正しいか

各設備種に超頂点を一つ設け、都市への接続辺を設置費とする。実際に選ばない超頂点まで接続させる必要はないので、使用する設備種の四通りについて、選んだ超頂点だけと全都市を覆う最小全域木を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OptionalAirportPortNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,1,1},b{1,1,10};std::vector<FacilityBridge>r;
    assert(optional_terminal_network(a,b,r)==4);
}
~~~
{% endraw %}
