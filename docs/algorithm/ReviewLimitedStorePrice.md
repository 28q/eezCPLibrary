---
title: 閾値別の購入数と負評価数の制約下での価格×個数最大化
documentation_of: ../../daily/algorithm/ReviewLimitedStorePrice.hpp
---

各客には好意的に買う上限 $a$ と購入自体の上限 $b$ がある。価格が $a$ より大きく $b$ 以下なら、買うが悪い評価を一件残す。 悪い評価の上限を守る最大売上と価格、購入人数、悪い評価数を返す。

## API

`review_limited_store_price(buyers,limit)`。評価・購入の上限は非負32ビット、$a\le b$、人数100万以下。同収益は低い候補価格を優先。

~~~cpp
#include "daily/algorithm/ReviewLimitedStorePrice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,7},{5,6} };auto z=review_limited_store_price(a,1);assert(z.price==5 && z.revenue==10);
}
~~~

## 正当性と計算量

二つの上限値のどちらも跨がなければ各客の挙動は変わらないため、上限値そのものと0だけを試せばよい。購入人数と好意的な人数はそれぞれ $b\ge p$、$a\ge p$ の人数で、その差が悪い評価数。

時間 $O(N\log N)$、空間 $O(N)$。
