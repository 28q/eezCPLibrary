---
title: 定期的な在庫観測から自由消費と一定速度消費の最低量を計算する
documentation_of: ../../daily/algorithm/PeriodicStockConsumptionBounds.hpp
---

等時間隔の在庫数が与えられ、補充量は非負で自由である。消費は自由な場合と、在庫が正なら一定速度で減る場合の二通りを考える。 観測と両立する最小消費量を各方式について返し、後者の一区間あたりの必要速度も示す。

## API

`periodic_stock_consumption_bounds(stock)`。非負32ビットの観測列、100万件以下。観測が高々1件なら三値とも0。

~~~cpp
#include "daily/algorithm/PeriodicStockConsumptionBounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,5,15,5}; auto z=periodic_stock_consumption_bounds(a); assert(z.free_use==15 && z.constant_use==25 && z.interval_rate==10);
}
~~~

## 正当性と計算量

自由消費では各区間の正の減少分が最低量で、必要な補充を区間末に置けば達成できる。一定速度の最小値は観測減少の最大 $r$。区間初期在庫 $a_i$ から少なくとも $\min(a_i,r)$ が消費され、区間末に不足分を補充すれば全観測が成立する。

時間 $O(N)$、空間 $O(1)$。
