---
title: 前向き街道で移動前後に一度ずつ取引するときの最大差益
documentation_of: ../../daily/algorithm/RouteOrderedTrade.hpp
---

## 問題

番号が増加する道を少なくとも一度通り、先の街で購入し後の街で売却する最大差益とその二地点。

## API

`route_ordered_trade(prices,roads)`。全辺 `(u,v)` に対し $0\le u<v<N$。少なくとも一道路を通る売買の `(利益,買う都市,売る都市)` を返す。同率は購入都市、売却都市の順に小さい方。道がなければ `nullopt`。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

都市を番号順に処理すると、そこから買わずに到着した場合の最安購入元を、すべての先行都市から既に受け取っている。そこで売る候補を評価してから、今買う候補も足して次の都市へ伝える。負の利益も有効な取引として扱う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RouteOrderedTrade.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>p{7,3,1};std::vector<std::pair<int,int>>e{{0,2},{1,2}};
    assert(std::get<0>(*route_ordered_trade(p,e))==-2);
}
~~~
{% endraw %}
