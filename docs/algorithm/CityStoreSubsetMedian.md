---
title: 残す店舗を選び全住宅から最寄り店までの距離和を最小化する
documentation_of: ../../daily/algorithm/CityStoreSubsetMedian.hpp
---

住宅と店舗候補の格子座標、残す店舗数 K に対し、各住宅から最寄りの選択店舗までのマンハッタン距離の総和を最小化する。

## API

`city_store_subset_median(houses,sites,k)`。候補20以下。住宅があって店舗数0なら nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CityStoreSubsetMedian.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=city_store_subset_median({{0,0},{0,3}},{{0,2},{9,0}},1); assert(v && v->first==3 && v->second[0]==0);
}
~~~
{% endraw %}

## 正当性

選ぶ店舗の番号を昇順に列挙すれば各 K 部分集合が一度だけ現れる。探索中の住宅別最短距離を新しい店舗との距離で更新して葉で合計する。

## 計算量・制約

$P$ 候補、$H$ 住宅として時間上界 $O((H+1)2^P)$、空間 $O((H+1)(K+1))$。
