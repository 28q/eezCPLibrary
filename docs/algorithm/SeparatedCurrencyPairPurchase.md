---
title: 両替できない複数財布の範囲で買う二品の価値総和を最大化する
documentation_of: ../../daily/algorithm/SeparatedCurrencyPairPurchase.hpp
---

各品は一つの通貨でしか買えず、通貨ごとに独立した予算がある。相異なる二品をちょうど一つずつ購入する。 最大合計価値と対象の元添字を返す。二品購入不可能なら解なし。

## API

`separated_currency_pair_purchase(items,budgets)`。価格・価値は32ビット非負。通貨は0始まりで二種類に限らない。

~~~cpp
#include "daily/algorithm/SeparatedCurrencyPairPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<CurrencyItem>a{ {0,4,5},{0,2,8},{1,3,3} }; std::vector<std::uint32_t>b{5,3}; assert(separated_currency_pair_purchase(a,b)->value==11);
}
~~~

## 正当性と計算量

異なる通貨なら各通貨で単品購入可能な最大価値を選べばよい。同じ通貨なら価格昇順で後の品を固定し、前の品の予算上限を二分探索、前方の価値最大から相手を得る。この二種類を全て比較する。

総品数 $N$、通貨数 $C$ で時間 $O(N\log N+C)$、空間 $O(N+C)$。
