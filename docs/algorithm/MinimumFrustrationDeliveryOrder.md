---
title: 機能グラフの前後制約違反の重み和を最小化する順位付け
documentation_of: ../../daily/algorithm/MinimumFrustrationDeliveryOrder.hpp
---

## 問題

各駅には自分より後に配給してほしい駅が一つあり、希望先に先に配ると駅固有の費用が掛かる。駅に一回ずつ配る総費用最小の順序を求める。

## API

`minimum_frustration_delivery_order(wanted,cost)`。`wanted[v]` が `v` より先なら `cost[v]` を払う。自己参照は費用 0。空配列可。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

希望は各駅から一辺ずつの関数グラフなので、入次数 0 の木部分を先に処理すれば違反はない。長さ 2 以上の各有向周では一つ以上の違反が必要で、最安辺を切ってその先から周回順に配ればその一つだけで済む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumFrustrationDeliveryOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [cost,order]=minimum_frustration_delivery_order({1,2,0},{5,1,7});
    assert(cost==1 && (order==std::vector<int>{2,0,1}));
}
~~~
{% endraw %}
