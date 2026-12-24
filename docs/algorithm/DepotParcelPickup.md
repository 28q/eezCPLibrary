---
title: 両側の届け先へ定員つきで配送し最終便だけ片道にする
documentation_of: ../../daily/algorithm/DepotParcelPickup.hpp
---

## 問題

原点にある荷物の届け先と1便の積載上限が与えられる。最終便を除いて原点に戻る条件で、数直線上の配送の最短総距離を求める。

## API

`depot_parcel_delivery(addresses,capacity)` は最短距離と便ごとに訪れる入力荷物番号を返す。

原点宛の荷物は運送なしで完了し trips には含めない。各便は原点から出発し、最後の便は最遠の届け先で終了する。非零の届け先があり定員0なら nullopt。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

原点をまたぐ便はそこで分けても距離が増えない。各側で遠い順に定員個ずつ組むと、各境界を越えなければならない便数の下界を全て同時に達成できる。全便を戻す距離から、最遠の1便の帰路だけを引くのが最適。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DepotParcelPickup.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{-4,-2,3};
    auto s=depot_parcel_delivery(p,2);assert(s && s->distance==10);
}
~~~
{% endraw %}
