---
title: 箱の品質か追加料金で贈答条件を満たし、満足する人数を最大化する
documentation_of: ../../daily/algorithm/GiftBoxOrUpgradeAllocation.hpp
---

各人に最低価格の品を渡す。品質の足りる箱を一箱使うか、品を指定額まで値上げするとその人が満足する。 全員の最低価格を支払えるときの最大満足人数を返す。予算不足は解なし。

## API

`gift_box_or_upgrade_allocation(boxes,people,budget)`。三つ組は必要箱品質・最低価格・昇格価格、100万人・100万箱以下。

~~~cpp
#include "daily/algorithm/GiftBoxOrUpgradeAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> f{ {2,1,8},{1,1,3} };assert(gift_box_or_upgrade_allocation({2},f,4)==2);
}
~~~

## 正当性と計算量

品質の低い箱から、使う資格のある人のうち昇格差額最大の人に渡す。別人が受け取った解では、相手の箱があれば交換し、無ければ残る有料昇格の差額を下げられる。残った人を安い順に昇格する。

総人数と箱数の和を $N$ として時間 $O(N\log N)$、空間 $O(N)$。
