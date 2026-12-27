---
title: 日々の為替と通貨別の値札から、予算内に指定点数を買える最初の日を求める
documentation_of: ../../daily/algorithm/EarliestExchangePurchases.hpp
---

各日の通貨別為替レート、各品の通貨と値札が与えられる。各品は一度まで、それまでのどの日でも購入可能である。 指定点数を予算内に買える最初の日と、購入品番号・購入日の組を返す。無理なら解なし。

## API

`earliest_exchange_purchases(rates,goods,k,budget)`。rates[通貨][日]、goodsは(通貨番号,現地価格)。日・各番号0始まり。kは正、通貨・日が空なら解なし。

~~~cpp
#include "daily/algorithm/EarliestExchangePurchases.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> r{ {5,2},{3,4} }; std::vector<std::pair<std::size_t,std::uint32_t>> g{ {0,1},{1,2} }; auto z=earliest_exchange_purchases(r,g,2,8); assert(z->day==1 && z->cost==8);
}
~~~

## 正当性と計算量

期限を固定すると各通貨で最安だった日に買えるため、全商品の換算最安値の小さい順に選べばよい。期限を延ばすと悪化しないので二分探索し、最小期限で証人を作る。

通貨数 $C$、日数 $D$、商品数 $N$。時間 $O(CD+(C+N\log N)\log(D+1))$、追加空間 $O(CD+N)$。
