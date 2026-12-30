---
title: 全値の共通除数による切り上げと多重集合の差の費用を含む最大総和
documentation_of: ../../daily/algorithm/SharedDiscountRetagProfit.hpp
---

全商品の価格を同じ整数 $d\ge2$ で割って切り上げる。旧値札を別商品にも使えるが、不足の値札には固定費用がかかる。 最大正味収入と、最も小さい最適除数を返す。

## API

`shared_discount_retag_profit(prices,fee)`。正価格・品数は100万以下。

~~~cpp
#include "daily/algorithm/SharedDiscountRetagProfit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{1,2,4};assert(shared_discount_retag_profit(p,1).first==3);
}
~~~

## 正当性と計算量

割引後が $j$ の品数は旧価格が $((j-1)d,jd]$ に入る個数で、累積和から求まる。その個数から旧 $j$ 値札の在庫を引いた正部分だけを印刷する。最大価格以上の除数では全品1になり、残る候補は同じ。

品数 $N$、最大価格 $V$ に対して時間 $O(N+V\log(V+2))$、空間 $O(V)$。
