---
title: 全価格が日ごとに 1 増えるとき固定予算で選べる累計個数
documentation_of: ../../daily/algorithm/RisingDailyStorePrices.hpp
---

各店には毎日一品ずつ在庫が入る。初日の価格は店ごとに異なり、全店で一日ごとに1上がる。予算は日ごとに同じ額へ戻り、繰越不可。 購入できる全期間の最大個数を返す。

## API

`rising_daily_purchase_count(prices,budget)`。初日価格・予算は非負32ビット、件数は32ビット以内。

~~~cpp
#include "daily/algorithm/RisingDailyStorePrices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,1}; assert(rising_daily_purchase_count(a,4)==5);
}
~~~

## 正当性と計算量

その日に $k$ 個以上買えることと、初日が安い順の $k$ 品を買えることは同値。初日価格の累積和を $s_k$ とすると、そのような日数は $s_k\le B$ のとき $1+\lfloor(B-s_k)/k\rfloor$、他は0。各日の最大個数を $k$ ごとの日数に分解して足す。

時間 $O(N\log N)$、空間 $O(N)$。
