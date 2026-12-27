---
title: 専用端子と共用端子を持つ設備に、最多数の機器を最少費用で取り付ける
documentation_of: ../../daily/algorithm/CompatiblePortPurchases.hpp
---

各機器は一つの規格の端子を一つ使い、一度だけ買える。規格ごとの専用端子数と、どの規格でも使える共用端子数を与える。 設置台数を最大にし、同じ台数の中で合計代金を最小にする。購入添字と使用する端子種別を返す。

## API

`compatible_port_purchases(devices,dedicated,universal)`。各品は0始まり規格・32ビット価格。100万品以下。

~~~cpp
#include "daily/algorithm/CompatiblePortPurchases.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,std::uint32_t>> a{ {1,3},{1,4},{0,1} }; std::vector<std::size_t> d{1,0}; auto z=compatible_port_purchases(a,d,1); assert(z.cost==4 && z.devices.size()==2);
}
~~~

## 正当性と計算量

同規格なら安い品で高い品を交換できる。専用端子が使えるときは、その規格の最安の品を専用に置いてよい（共用なら専用へ移せ、未選択なら別の品と交換できる）。残る機器は共用端子へ安いものから順に選べば台数・費用とも最適。

機器数 $N$・規格数 $K$ に対し時間 $O(N\log N+K)$、空間 $O(N+K)$。
