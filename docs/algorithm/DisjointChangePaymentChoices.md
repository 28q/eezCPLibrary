---
title: 支払額と釣銭に同じ額面がない最少枚数表現の支払額を数える
documentation_of: ../../daily/algorithm/DisjointChangePaymentChoices.hpp
---

1から始まり各額面が次を割り切る通貨系と価格が与えられる。支払額と釣銭はそれぞれ最少枚数で払い、両者に共通の額面がない。 この条件で価格を精算する異なる支払額の数を正確に返す。

## API

`disjoint_change_payment_choices(coins,price)`。1〜64種の正64ビット額面、価格も非負64ビット。支払額自体は返さず、候補数は64ビット。

~~~cpp
#include "daily/algorithm/DisjointChangePaymentChoices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,5,10};assert(disjoint_change_payment_choices(a,9)==3);
}
~~~

## 正当性と計算量

最少枚数表現は上位額面の取れる最大枚数を用いる混合基数表現に一致する。下位桁の価格と繰上りの和 $s$ を基数 $r$ で見ると、正の支払差 $s$（$s<r$）か負の釣銭差 $s-r$（$s>0$）だけ。零を二通りに数えず、各決定が支払・釣銭の桁を一意に定める。最上位は残額を支払うのみ。

額面数 $D$ に対し時間 $O(D)$、追加空間 $O(1)$。
