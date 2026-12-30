---
title: 容量・開始先行制約付き対座標訪問の一次元最短巡回
documentation_of: ../../daily/algorithm/ParcelPickupDeliveryTour.hpp
---

## 問題

数直線の各荷物の集荷先・配送先と車の定員、始終点が与えられる。各荷物を必ず受け取ってから対応する配送先へ運ぶ最短距離と順序を求める。

## API

`parcel_pickup_delivery_tour(parcels,start,goal,capacity)` は最短距離・各荷物の集荷/配送イベント順を返す。

10個までの区別される荷物。1個が定員1を使用。通り過ぎるだけではサービスを実行したことにならない。visits は (荷物番号, 配送ならtrue・集荷ならfalse)。全件終了後に goal へ進む。

## 計算量

N は入力要素数。 時間 $O(N^2 3^N)$、領域 $O(N3^N)$。

## なぜ正しいか

荷物の状態は未集荷・車内・配送済の3種。全状態を3進数で表し、直前に立ち寄った地点を加えたDPを作る。車内数が定員未満なら集荷、車内なら配送を追加する。各操作で状態番号が必ず増えるので最短距離と親を順に求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParcelPickupDeliveryTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> p{std::pair{2,4},std::pair{3,5}};
    auto s=parcel_pickup_delivery_tour(p,0,5,2);assert(s && s->distance==5);
}
~~~
{% endraw %}
